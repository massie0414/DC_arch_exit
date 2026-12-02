#!/usr/bin/env bash
set -eo pipefail
export PATH=/usr/bin:/bin:/mingw64/bin
source /opt/toolchains/dc/kos/environ.sh
set -u
cd -- "$(dirname -- "$0")/.."
printf 'DreamSDK KOS: %s\n' "$KOS_BASE"
sh-elf-gcc --version | head -n 1
if [ "${1:-all}" = rebuild ]; then
    make clean
    exec make all
fi
exec make "${1:-all}"
