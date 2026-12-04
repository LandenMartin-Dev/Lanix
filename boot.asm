[BITS 16]
[ORG 0x7C00]

KERNEL_OFFSET equ 0x1000

start:
    mov [BOOT_DRIVE], dl    ; Save boot drive number passed by BIOS

    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    ; Clear screen (80x25 text mode)
    mov ax, 0x0003
    int 0x10

    ; Load kernel from sector 2 into memory at 0x1000 (16 sectors = 8 KB)
    mov bx, KERNEL_OFFSET   ; Destination address (0x0000:0x1000)
    mov ah, 0x02            ; BIOS read sectors
    mov al, 16              ; Number of sectors to read
    mov ch, 0x00            ; Cylinder 0
    mov cl, 0x02            ; Sector 2 (sector 1 is this bootloader)
    mov dh, 0x00            ; Head 0
    mov dl, [BOOT_DRIVE]    ; Drive number
    int 0x13
    jc disk_error

    ; Switch from 16-bit Real Mode to 32-bit Protected Mode
    cli
    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 0x1             ; Enable Protected Mode
    mov cr0, eax

    jmp CODE_SEG:init_pm    ; Far jump to flush pipeline and enter 32-bit mode

disk_error:
    cli
    hlt
    jmp disk_error

; --- Global Descriptor Table (GDT) ---
gdt_start:
    dq 0x0                  ; Null descriptor

gdt_code:                   ; Code segment: base=0, limit=4GB, exec/read
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10011010b
    db 11001111b
    db 0x00

gdt_data:                   ; Data segment: base=0, limit=4GB, read/write
    dw 0xFFFF
    dw 0x0000
    db 0x00
    db 10010010b
    db 11001111b
    db 0x00

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

; --- 32-Bit Protected Mode Entry ---
[BITS 32]
init_pm:
    mov ax, DATA_SEG
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov esp, 0x90000        ; Set up 32-bit stack

    call KERNEL_OFFSET      ; Jump to entry.asm (_start) at 0x1000

stop:
    cli
    hlt
    jmp stop

BOOT_DRIVE db 0

times 510 - ($ - $$) db 0
dw 0xAA55