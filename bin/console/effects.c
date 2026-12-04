#include "bin/console/effects.h"
#include "boot/coms/console.h"

static unsigned char active_color = VGA_COLOR_DEFAULT;

unsigned char vga_make_color(unsigned char fg, unsigned char bg) {
    return (unsigned char)((bg << 4) | (fg & 0x0F));
}

unsigned char get_color(void) {
    return active_color;
}

void set_color(unsigned char color) {
    active_color = color;
}

void reset_color(void) {
    active_color = VGA_COLOR_DEFAULT;
}

void print_color(const char *str, unsigned char color) {
    unsigned char prev = active_color;
    active_color = color;
    print(str);
    active_color = prev;
}