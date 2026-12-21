#!/bin/sh
# Boot the x64 UEFI game on macOS (Intel or Apple Silicon).
set -eu
cd "$(dirname "$0")"
export PATH="/opt/homebrew/bin:/usr/local/bin:$PATH"
if ! command -v qemu-system-x86_64 >/dev/null; then
  echo "Установите QEMU через Homebrew командой brew install qemu"
  exit 1
fi
firmware="$(dirname "$(command -v qemu-system-x86_64)")/../share/qemu"
disk=$(mktemp -d "${TMPDIR:-/tmp}/invaders.XXXXXXXX")
cleanup() {
  rm -f "$disk/esp/EFI/BOOT/BOOTX64.EFI" "$disk/vars.fd"
  rmdir "$disk/esp/EFI/BOOT" "$disk/esp/EFI" "$disk/esp" "$disk"
}
trap cleanup EXIT
mkdir -p "$disk/esp/EFI/BOOT"
cp disk/EFI/BOOT/BOOTX64.EFI "$disk/esp/EFI/BOOT/"
cp "$firmware/edk2-i386-vars.fd" "$disk/vars.fd"
if [ "${1:-}" = "--test" ]; then
  set -- -display none -qmp stdio
else
  echo "Enter — старт, G — казино, пробел — крутить, V — голубь, F — автоогонь."
  set -- -display cocoa
fi
cd "$disk"
qemu-system-x86_64 -name "Space Invaders UEFI - Casino Golubino" \
  -machine q35 -accel tcg -m 256 -nic none -serial none -monitor none \
  -vga std -global VGA.xres=800 -global VGA.yres=600 \
  -drive "if=pflash,unit=0,format=raw,readonly=on,file=$firmware/edk2-x86_64-code.fd" \
  -drive if=pflash,unit=1,format=raw,file=vars.fd \
  -drive if=virtio,format=raw,readonly=on,file=fat:ro:esp "$@"
