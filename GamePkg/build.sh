#!/bin/sh
set -eu
cd "$(dirname "$0")"
inc="${EDK2:?Set EDK2 to the edk2 directory}/MdePkg/Include"
mkdir -p build ../EFI/BOOT
clang --target=x86_64-pc-windows-msvc -I"$inc" -I"$inc/X64" -ffreestanding -fshort-wchar -mno-red-zone -fno-stack-protector -Wall -Wextra -Werror -O2 -c Main.c -o build/Main.obj
if [ -n "${ZIG:-}" ]; then set -- "$ZIG" lld-link; else set -- lld-link; fi
"$@" /subsystem:efi_application /entry:UefiMain /nodefaultlib /machine:x64 /timestamp:0 /out:../EFI/BOOT/BOOTX64.EFI build/Main.obj
