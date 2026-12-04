[BITS 32]
[extern boot_init]
[extern __bss_start]
[extern __bss_end]

section .text.entry
global _start
_start:
    ; Zero-initialize the .bss section
    mov edi, __bss_start
    mov ecx, __bss_end
    sub ecx, edi
    xor eax, eax
    cld
    rep stosb

    call boot_init

.hang:
    cli
    hlt
    jmp .hang