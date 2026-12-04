[BITS 16]
[ORG 0x7C00]

KERNEL_OFFSET equ 0x1000

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    sti

    mov [BOOT_DRIVE], dl    ; Save boot drive number after DS is zeroed

    ; Set 80x25 16-color text mode (clears screen and resets cursor)
    mov ax, 0x0003
    int 0x10

    ; Disable blinking attribute so all 16 background colors are available
    mov ax, 0x1003
    xor bl, bl
    int 0x10

    ; Reset boot disk controller
    xor ax, ax
    mov dl, [BOOT_DRIVE]
    int 0x13
    jc disk_error

    ; Read 17 sectors from Cylinder 0, Head 0, Sector 2 -> 0x1000..0x3200
    mov bx, KERNEL_OFFSET
    mov ah, 0x02
    mov al, 17
    mov ch, 0x00
    mov cl, 0x02
    mov dh, 0x00
    mov dl, [BOOT_DRIVE]
    int 0x13
    jc disk_error

    ; Read 18 sectors from Cylinder 0, Head 1, Sector 1 -> 0x3200..0x5600
    ; (35 sectors total = 17,920 bytes, staying within 18 sectors/track)
    mov bx, KERNEL_OFFSET + (17 * 512)
    mov ah, 0x02
    mov al, 18
    mov ch, 0x00
    mov cl, 0x01
    mov dh, 0x01
    mov dl, [BOOT_DRIVE]
    int 0x13
    jc disk_error

    ; Enable Fast A20 line
    in al, 0x92
    test al, 0x02
    jnz .a20_enabled
    or al, 0x02
    and al, 0xFE
    out 0x92, al
.a20_enabled:

    ; Switch from 16-bit Real Mode to 32-bit Protected Mode
    cli
    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 0x1
    mov cr0, eax

    jmp CODE_SEG:init_pm

disk_error:
    mov si, DISK_ERR_MSG
.print_err:
    lodsb
    or al, al
    jz .halt
    mov ah, 0x0E
    xor bh, bh
    int 0x10
    jmp .print_err
.halt:
    cli
    hlt
    jmp .halt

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

    mov esp, 0x90000
    xor ebp, ebp

    call KERNEL_OFFSET      ; Jump to boot/entry.asm (_start) at 0x1000

stop:
    cli
    hlt
    jmp stop

BOOT_DRIVE   db 0
DISK_ERR_MSG db "Disk read error!", 0

times 510 - ($ - $$) db 0
dw 0xAA55