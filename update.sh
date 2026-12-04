#!/usr/bin/env bash
set -e

SRC="boot.asm"
BIN="boot.bin"
IMG="boot.img"


nasm -f bin "$SRC" -o "$BIN"
dd if=/dev/zero of="$IMG" bs=512 count=2880 status=none
dd if="$BIN" of="$IMG" conv=notrunc status=none


if [ "$1" = "--run" ]; then
    qemu-system-x86_64 -drive format=raw,file="$IMG"
fi