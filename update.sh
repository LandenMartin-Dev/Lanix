#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="build"
BOOT_SRC="boot.asm"
ENTRY_SRC="boot/entry.asm"
LINKER_SCRIPT="boot/linker.ld"
IMG="Lanix.img"
MAX_KERNEL_BYTES=$((35 * 512))

CFLAGS="-m32 -ffreestanding -fno-pie -fno-stack-protector -fcf-protection=none -O2 -Wall -Wextra -I."

if [ "${1:-}" = "--clean" ]; then
    rm -rf "$BUILD_DIR" "$IMG" boot.img
    echo "Cleaned build artifacts."
    exit 0
fi

for tool in nasm gcc ld dd; do
    if ! command -v "$tool" >/dev/null 2>&1; then
        echo "Error: required tool '$tool' is not installed." >&2
        exit 1
    fi
done

# Wipe build/ and stale image names so deleted or moved files don't linger
rm -rf "$BUILD_DIR" boot.img
mkdir -p "$BUILD_DIR"

# 1. Assemble bootloader and verify exact 512-byte boot sector size
nasm -f bin "$BOOT_SRC" -o "$BUILD_DIR/boot.bin"
BOOT_SIZE=$(wc -c < "$BUILD_DIR/boot.bin")
if [ "$BOOT_SIZE" -ne 512 ]; then
    echo "Error: boot.bin must be 512 bytes (got ${BOOT_SIZE})." >&2
    exit 1
fi

# 2. Assemble entry stub (pinned first via boot/linker.ld at 0x1000)
nasm -f elf32 "$ENTRY_SRC" -o "$BUILD_DIR/entry.o"
OBJS=("$BUILD_DIR/entry.o")

# 3. Auto-discover and assemble any extra .asm files anywhere in the repo
while IFS= read -r src; do
    obj="$BUILD_DIR/${src#./}.o"
    mkdir -p "$(dirname "$obj")"
    nasm -f elf32 "$src" -o "$obj"
    OBJS+=("$obj")
done < <(find . -path "./$BUILD_DIR" -prune -o -type f -name "*.asm" ! -path "./$BOOT_SRC" ! -path "./$ENTRY_SRC" -print)

# 4. Auto-discover and compile every .c file anywhere in the repo
while IFS= read -r src; do
    obj="$BUILD_DIR/${src#./}.o"
    mkdir -p "$(dirname "$obj")"
    gcc $CFLAGS -c "$src" -o "$obj"
    OBJS+=("$obj")
done < <(find . -path "./$BUILD_DIR" -prune -o -type f -name "*.c" -print)

# 5. Link all object files into a flat binary at 0x1000
ld -m elf_i386 -T "$LINKER_SCRIPT" "${OBJS[@]}" -o "$BUILD_DIR/kernal.bin"

KERNEL_SIZE=$(wc -c < "$BUILD_DIR/kernal.bin")
if [ "$KERNEL_SIZE" -gt "$MAX_KERNEL_BYTES" ]; then
    echo "Error: kernal.bin is ${KERNEL_SIZE} bytes (max ${MAX_KERNEL_BYTES}). Increase sector reads in boot.asm." >&2
    exit 1
fi

# 6. Build 1.44MB floppy image (sector 1 = bootloader, sector 2+ = kernel)
dd if=/dev/zero of="$IMG" bs=512 count=2880 status=none
dd if="$BUILD_DIR/boot.bin" of="$IMG" conv=notrunc status=none
dd if="$BUILD_DIR/kernal.bin" of="$IMG" bs=512 seek=1 conv=notrunc status=none

echo "Built $IMG (kernel: ${KERNEL_SIZE} / ${MAX_KERNEL_BYTES} bytes)"

if [ "${1:-}" = "--run" ]; then
    qemu-system-x86_64 -drive format=raw,file="$IMG",if=floppy
fi