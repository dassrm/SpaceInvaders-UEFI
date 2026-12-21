#!/bin/sh
# Space Invaders for UEFI. Requires QEMU system x86, GUI and OVMF.
set -eu
cd "$(dirname "$0")"
if [ ! -f disk/EFI/BOOT/BOOTX64.EFI ]; then
    echo 'Extract the entire ZIP archive, including disk/EFI/BOOT.' >&2
    exit 1
fi
if ! command -v qemu-system-x86_64 >/dev/null 2>&1; then
    echo 'Debian/Ubuntu: sudo apt install qemu-system-x86 qemu-system-gui ovmf' >&2
    exit 1
fi
share="$(dirname "$(command -v qemu-system-x86_64)")/../share/qemu"
if [ -r /usr/share/OVMF/OVMF_CODE_4M.fd ] && [ -r /usr/share/OVMF/OVMF_VARS_4M.fd ]; then
    code=/usr/share/OVMF/OVMF_CODE_4M.fd
    vars=/usr/share/OVMF/OVMF_VARS_4M.fd
elif [ -r /usr/share/OVMF/OVMF_CODE.fd ] && [ -r /usr/share/OVMF/OVMF_VARS.fd ]; then
    code=/usr/share/OVMF/OVMF_CODE.fd
    vars=/usr/share/OVMF/OVMF_VARS.fd
elif [ -r "$share/edk2-x86_64-code.fd" ] && [ -r "$share/edk2-i386-vars.fd" ]; then
    code="$share/edk2-x86_64-code.fd"
    vars="$share/edk2-i386-vars.fd"
else
    echo 'UEFI firmware not found. Debian/Ubuntu: sudo apt install ovmf' >&2
    exit 1
fi
if [ "${1:-}" = --test ]; then
    set -- -display none -qmp stdio
else
    set --
fi
exec qemu-system-x86_64 -name "Space Invaders UEFI" -machine q35 -accel tcg -m 256 \
    -nic none -serial none -monitor none -vga std -global VGA.xres=800 -global VGA.yres=600 \
    -drive "if=pflash,unit=0,format=raw,readonly=on,file=$code" \
    -drive "if=pflash,unit=1,format=raw,snapshot=on,file=$vars" \
    -drive "if=virtio,format=raw,readonly=on,file=fat:ro:disk" "$@"
