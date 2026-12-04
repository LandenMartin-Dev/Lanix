#include "boot/coms/console.h"
#include "boot/coms/io.h"

/* Keymap tables linked from bin/console/bytecode/en-US.c */
extern const char scancode_normal[128];
extern const char scancode_shift[128];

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

        /* Ignore key release events and out-of-range scancodes */
        if ((sc & 0x80) || sc >= 128) {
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
    if (max_len <= 0) {
        return;
    }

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