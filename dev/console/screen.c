#include "boot/coms/console.h"
#include "boot/coms/io.h"
#include "bin/console/effects.h"

#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH   80
#define VGA_HEIGHT  25

static volatile unsigned short *const vga_buffer = (volatile unsigned short *)VGA_ADDRESS;
static int cursor_x = 0;
static int cursor_y = 0;

static unsigned short vga_entry(char c, unsigned char color) {
    return (unsigned short)(unsigned char)c | ((unsigned short)color << 8);
}

static void update_cursor(void) {
    unsigned short pos = (unsigned short)(cursor_y * VGA_WIDTH + cursor_x);
    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((pos >> 8) & 0xFF));
}

void clear_screen(void) {
    unsigned short blank = vga_entry(' ', get_color());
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

    unsigned short blank = vga_entry(' ', get_color());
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
        if (cursor_x > 0 || cursor_y > 0) {
            if (cursor_x > 0) {
                cursor_x--;
            } else {
                cursor_y--;
                cursor_x = VGA_WIDTH - 1;
            }
            vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(' ', get_color());
        }
    } else {
        if (cursor_x >= 0 && cursor_x < VGA_WIDTH && cursor_y >= 0 && cursor_y < VGA_HEIGHT) {
            vga_buffer[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(c, get_color());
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