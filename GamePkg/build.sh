#!/usr/bin/env bash
# Build the application with EDK II BaseTools, not the desktop SDL Makefile.
set -eo pipefail
project=$(cd "$(dirname "$0")/.." && pwd -P)
edk=$(cd "${EDK2:?Set EDK2 to an EDK II workspace}" && pwd -P)
if [[ "$edk$project" =~ [[:space:]] ]]; then
  echo "EDK II requires paths without spaces." >&2
  exit 1
fi
if [[ ! -d "$edk/MdePkg/Library/MipiSysTLib/mipisyst/library/include" ]]; then
  echo "Missing MIPI submodule. See README.md for the EDK II checkout steps." >&2
  exit 1
fi
cd "$edk"
unset WORKSPACE CONF_PATH EDK_TOOLS_PATH CLANG_BIN
export PACKAGES_PATH="$project"
export PYTHON_COMMAND="${PYTHON_COMMAND:-python3}"
# For a standalone application GenFw is the only native BaseTools program
# required. Make also builds its Common library. Other tools run from Python.
make -C BaseTools/Source/C -j4 GenFw
source edksetup.sh
# Prefer the native GenFw over the Bash 4 wrapper on macOS.
export PATH="$EDK_TOOLS_PATH/Source/C/bin:$PATH"
if [[ -n "${ZIG:-}" ]]; then
  # One matching LLVM version for clang, llvm-lib and lld-link, including LTO.
  # EDK II generates all flags, source lists, libraries and link commands.
  export ZIG
  export PATH="$project/GamePkg/llvm-tools:$PATH"
fi
for tool in clang llvm-lib lld-link nasm GenFw build; do
  command -v "$tool" >/dev/null || { echo "Missing $tool" >&2; exit 1; }
done
clang --version | head -1
nasm -v
build -p GamePkg/GamePkg.dsc -a X64 -b RELEASE -t CLANGPDB \
  -n 4 -y "$WORKSPACE/Build/GamePkg/BuildReport.txt" -Y LIBRARY -Y BUILD_FLAGS
efi="$WORKSPACE/Build/GamePkg/RELEASE_CLANGPDB/X64/SpaceInvaders.efi"
test -s "$efi"
mkdir -p "$project/EFI/BOOT" "$project/EFI/GAMES" "$project/disk/EFI/BOOT"
cp "$efi" "$project/EFI/BOOT/BOOTX64.EFI"
cp "$efi" "$project/EFI/GAMES/Game.efi"
cmp "$efi" "$project/EFI/BOOT/BOOTX64.EFI"
cmp "$efi" "$project/EFI/GAMES/Game.efi"
# Keep the disk used by all three launchers in the GitHub ZIP up to date.
cp "$efi" "$project/disk/EFI/BOOT/BOOTX64.EFI"
cmp "$efi" "$project/disk/EFI/BOOT/BOOTX64.EFI"
file "$efi"
shasum -a 256 "$project/EFI/BOOT/BOOTX64.EFI"
