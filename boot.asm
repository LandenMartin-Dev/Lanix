[BITS 16]
[ORG 0x7C00]


start:
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    
    mov ax, 0x0003
    int 0x10

    cld
    mov si, msg


qprintf:
    lodsb
    or al, al
    jz stop

    mov ah, 0x0E
    mov bh, 0x00
    int 0x10
    jmp qprintf


stop:
    cli
    hlt
    jmp stop


msg db 'Hello, World!', 0x0D, 0x0A, 0
times 510 - ($ - $$) db 0
dw 0xAA55