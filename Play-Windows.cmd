@echo off
setlocal EnableExtensions DisableDelayedExpansion
pushd "%~dp0" || exit /b 1
if not exist "disk\EFI\BOOT\BOOTX64.EFI" (
    echo Extract the entire ZIP archive, including disk\EFI\BOOT.
    goto fail
)
set "QDIR=%ProgramFiles%\qemu"
if not exist "%QDIR%\qemu-system-x86_64.exe" if defined ProgramW6432 set "QDIR=%ProgramW6432%\qemu"
if not exist "%QDIR%\qemu-system-x86_64.exe" (
    echo QEMU x64 was not found. Install it from https://qemu.weilnetz.de/w64/
    echo Use the default folder C:\Program Files\qemu
    goto fail
)
set "FW=%QDIR%\share"
if not exist "%FW%\edk2-x86_64-code.fd" set "FW=%QDIR%\share\qemu"
if not exist "%FW%\edk2-x86_64-code.fd" goto firmware
if not exist "%FW%\edk2-i386-vars.fd" goto firmware
"%QDIR%\qemu-system-x86_64.exe" -name "Space Invaders UEFI" -machine q35 -accel tcg -m 256 ^
    -nic none -serial none -monitor none -vga std -global VGA.xres=800 -global VGA.yres=600 ^
    -drive "if=pflash,unit=0,format=raw,readonly=on,file=%FW%\edk2-x86_64-code.fd" ^
    -drive "if=pflash,unit=1,format=raw,snapshot=on,file=%FW%\edk2-i386-vars.fd" ^
    -drive "if=virtio,format=raw,readonly=on,file=fat:ro:disk"
if errorlevel 1 goto fail
popd
exit /b 0
:firmware
echo EDK II firmware files missing. Install the full QEMU x64 package with firmware.
:fail
pause
popd
exit /b 1
