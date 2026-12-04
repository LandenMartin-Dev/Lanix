static inline void outb(unsigned short port, unsigned char val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static void disable_cursor(void) {
    outb(0x3D4, 0x0A);      // Select Cursor Start Register
    outb(0x3D5, 0x20);      // Set bit 5 to disable the hardware cursor
}

void kmain(void) {
    disable_cursor();

    volatile char *video_memory = (volatile char *)0xB8000;
    const char msg[] = "Hello, World!";

    for (int i = 0; msg[i] != '\0'; i++) {
        video_memory[i * 2] = msg[i];       // ASCII character byte
        video_memory[i * 2 + 1] = 0x07;     // Attribute byte (light gray on black)
    }

    while (1) {
        __asm__ volatile ("hlt");
    }
}