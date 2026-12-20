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
        send("g")
        casino = frame()
        assert casino.count(bytes.fromhex("fff4dc")) > 17000, "Missing reels"
        send("spc")
        spinning = frame()
        assert region(spinning, 90, 151, 460, 134) != region(casino, 90, 151, 460, 134)
        for _ in range(30):
            time.sleep(0.15)
            stopped = frame()
            if region(stopped, 120, 338, 400, 28) != region(spinning, 120, 338, 400, 28):
                break
        assert region(stopped, 460, 118, 24, 16) != region(casino, 460, 118, 24, 16)
        # The yellow X button is shown only for a pair with a peck remaining.
        if region(stopped, 133, 372, 20, 22).count(bytes.fromhex("ffcb64")) > 100:
            send("x")
            time.sleep(0.85)
            jackpot = frame()
            assert region(jackpot, 90, 160, 4, 100).count(bytes.fromhex("52faca")) > 200
        send("v")
        bird = frame()
        assert region(bird, 296, 398, 48, 50).count(bytes.fromhex("21c59e")) > 10
        send("spc")
        assert region(frame(), 300, 210, 40, 195).count(bytes.fromhex("ae5125")) > 10
        send("v")
        assert ship(frame()) == ship(menu)
        print("PASS: slots, spin, pigeon mode, projectiles, ship restored")
        print("PASS: UEFI boot, start, movement, auto-fire, score, pulse, pause, resume, reset")
    finally:
        if vm.poll() is None:
            qmp("quit")
            vm.wait(timeout=10)
