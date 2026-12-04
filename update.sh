#!/usr/bin/env bash
set -e

BOOT_SRC="boot.asm"
BOOT_BIN="boot.bin"

ENTRY_SRC="entry.asm"
ENTRY_OBJ="entry.o"

KERNEL_SRC="kernal.c"
KERNEL_OBJ="kernal.o"
KERNEL_BIN="kernal.bin"

IMG="boot.img"

# Assemble bootloader and 32-bit entry stub
nasm -f bin "$BOOT_SRC" -o "$BOOT_BIN"
nasm -f elf32 "$ENTRY_SRC" -o "$ENTRY_OBJ"

# Compile and link C kernel (entry.o must come first so _start sits at 0x1000)
gcc -m32 -ffreestanding -fno-pie -fcf-protection=none -fno-zero-initialized-in-bss -c "$KERNEL_SRC" -o "$KERNEL_OBJ"
ld -m elf_i386 -Ttext 0x1000 --oformat binary "$ENTRY_OBJ" "$KERNEL_OBJ" -o "$KERNEL_BIN"

# Create 1.44MB floppy image and write bootloader (sector 1) + kernel (sector 2+)
dd if=/dev/zero of="$IMG" bs=512 count=2880 status=none
dd if="$BOOT_BIN" of="$IMG" conv=notrunc status=none
dd if="$KERNEL_BIN" of="$IMG" bs=512 seek=1 conv=notrunc status=none

if [ "$1" = "--run" ]; then
    qemu-system-x86_64 -drive format=raw,file="$IMG"
fi

rm *.bin *.o