"""Test BOOTX64.EFI under real EDK II firmware in QEMU using QMP."""
import json
from pathlib import Path
import subprocess
import tempfile
import time

root = Path(__file__).resolve().parents[1]
launcher = root / "Play.command"


def receive():
    while True:
        line = vm.stdout.readline()
        if not line:
            raise RuntimeError("QEMU stopped before completing the test")
        reply = json.loads(line)
        if "event" not in reply:
            return reply


def qmp(command, **arguments):
    vm.stdin.write(json.dumps({"execute": command, "arguments": arguments}) + "\n")
    vm.stdin.flush()
    reply = receive()
    if "error" in reply:
        raise RuntimeError(reply["error"])
    return reply["return"]


def send(key):
    qmp("send-key", keys=[{"type": "qcode", "data": key}])
    time.sleep(0.25)


def frame():
    qmp("screendump", filename=str(snapshot))
    magic, size, maximum, rgb = snapshot.read_bytes().split(b"\n", 3)
    assert magic == b"P6" and maximum == b"255"
    if size != b"800 600":  # Firmware may start in a different video mode.
        return b""
    return rgb


def region(rgb, x, y, w, h):
    # The 640x480 drawing area is centered on the 800x600 display.
    start = ((60 + y) * 800 + 80 + x) * 3
    return b"".join(rgb[i:i + w * 3] for i in range(start, start + h * 2400, 2400))


def panel(rgb):
    return rgb.count(bytes.fromhex("101b35")) > 40000


def score(rgb):
    return region(rgb, 90, 18, 60, 15)


def ship(rgb):
    return region(rgb, 304, 422, 32, 20)


with tempfile.TemporaryDirectory() as tmp:
    snapshot = Path(tmp) / "screen.ppm"
    vm = subprocess.Popen([str(launcher), "--test"], text=True,
                          stdin=subprocess.PIPE, stdout=subprocess.PIPE)
    try:
        print("QEMU", receive()["QMP"]["version"]["qemu"])
        qmp("qmp_capabilities")
        for _ in range(80):
            time.sleep(0.5)
            menu = frame()
            if panel(menu):
                break
        assert panel(menu), "Startup screen did not appear"
        send("ret")
        assert not panel(frame()), "Enter did not start the game"
        send("right")
        assert ship(frame()) != ship(menu), "Ship did not move"
        send("f")
        for _ in range(24):
            time.sleep(0.25)
            playing = frame()
            if score(playing) != score(menu):
                break
        assert score(playing) != score(menu), "No points from automatic fire"
        send("x")
        assert region(frame(), 500, 21, 120, 8) != region(menu, 500, 21, 120, 8)
        send("p")
        paused = frame()
        assert panel(paused)
        time.sleep(0.3)
        assert paused == frame(), "Frame changed during pause"
        send("p")
        assert not panel(frame())
        send("r")
        reset = frame()
        assert score(reset) == score(menu) and ship(reset) == ship(menu)
        print("PASS: UEFI boot, start, movement, auto-fire, score, pulse, pause, resume, reset")
    finally:
        if vm.poll() is None:
            qmp("quit")
            vm.wait(timeout=10)
