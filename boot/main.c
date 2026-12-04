#include "boot/console.h"

#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH   80
#define VGA_HEIGHT  25

/* Keymap tables linked from bin/console/bytecode/en-US.c */
extern const char scancode_normal[128];
extern const char scancode_shift[128];
extern void kmain(void);

static volatile unsigned short *const vga_buffer = (volatile unsigned short *)VGA_ADDRESS;
static int cursor_x = 0;
static int cursor_y = 0;
static unsigned char current_color = VGA_COLOR_DEFAULT;

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static unsigned short vga_entry(char c, unsigned char color) {
    return (unsigned short)(unsigned char)c | ((unsigned short)color << 8);
}

static void enable_cursor(void) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, (inb(0x3D5) & 0xC0) | 13);
    outb(0x3D4, 0x0B);
    outb(0x3D5, (inb(0x3D5) & 0xE0) | 15);
}

static void update_cursor(void) {
    unsigned short pos = (unsigned short)(cursor_y * VGA_WIDTH + cursor_x);
    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((pos >> 8) & 0xFF));
}

void clear_screen(void) {
    unsigned short blank = vga_entry(' ', current_color);
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = blank;
    }
    cursor_x = 0;
    cursor_y = 0;
    update_cursor();
}

static void scroll(void) {
    if (cursor_y < VGA_HEIGHT) {
        return;
    }

    for (int y = 1; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[(y - 1) * VGA_WIDTH + x] = vga_buffer[y * VGA_WIDTH + x];
        }
    }

    unsigned short blank = vga_entry(' ', current_color);
    for (int x = 0; x < VGA_WIDTH; x++) {
        vga_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = blank;
    }

    cursor_y = VGA_HEIGHT - 1;
}

void putchar(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\r') {
        cursor_x = 0;
    } else if (c == '\t') {
        int spaces = 4 - (cursor_x % 4);
        for (int i = 0; i < spaces; i++) {
            putchar(' ');
        }
        return;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
        } else if (cursor_y > 0) {
            cursor_y--;
            cursor_x = VGA_WIDTH - 1;
        }
        vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(' ', current_color);
    } else {
        if (cursor_x >= 0 && cursor_x < VGA_WIDTH && cursor_y >= 0 && cursor_y < VGA_HEIGHT) {
            vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(c, current_color);
        }
        cursor_x++;
        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }

    scroll();
    update_cursor();
}

void print(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        putchar(str[i]);
    }
}

void print_color(const char *str, unsigned char color) {
    unsigned char prev = current_color;
    current_color = color;
    print(str);
    current_color = prev;
}

char get_char(void) {
    static int shift_held = 0;
    static int caps_lock = 0;
    static int extended = 0;

    while (1) {
        unsigned char status = inb(0x64);
        if (!(status & 0x01) || (status & 0x20)) {
            continue;
        }

        unsigned char sc = inb(0x60);

        if (sc == 0xE0) {
            extended = 1;
            continue;
        }

        if (extended) {
            extended = 0;
            if (sc == 0x1C) {
                return '\n';    /* Keypad Enter */
            }
            if (sc == 0x35) {
                return '/';     /* Keypad Divide */
            }
            continue;
        }

        /* Shift key press / release */
        if (sc == 0x2A || sc == 0x36) {
            shift_held = 1;
            continue;
        }
        if (sc == 0xAA || sc == 0xB6) {
            shift_held = 0;
            continue;
        }

        /* Caps Lock toggle */
        if (sc == 0x3A) {
            caps_lock = !caps_lock;
            continue;
        }

        /* Ignore key release events */
        if (sc & 0x80) {
            continue;
        }

        if (sc >= 128) {
            continue;
        }

        char c = shift_held ? scancode_shift[sc] : scancode_normal[sc];
        if (c == 0) {
            continue;
        }

        /* Apply Caps Lock to alphabetic characters */
        if (caps_lock) {
            if (c >= 'a' && c <= 'z') {
                c = (char)(c - 'a' + 'A');
            } else if (c >= 'A' && c <= 'Z') {
                c = (char)(c - 'A' + 'a');
            }
        }

        return c;
    }
}

void read_line(char *buffer, int max_len) {
    int len = 0;

    while (1) {
        char c = get_char();

        if (c == '\n') {
            buffer[len] = '\0';
            putchar('\n');
            return;
        } else if (c == '\b') {
            if (len > 0) {
                len--;
                putchar('\b');
            }
        } else if (c == '\t') {
            if (len < max_len - 1) {
                buffer[len++] = ' ';
                putchar(' ');
            }
        } else if (len < max_len - 1) {
            buffer[len++] = c;
            putchar(c);
        }
    }
}

void boot_main(void) {
    clear_screen();
    enable_cursor();
    kmain();
}