#ifndef CONSOLE_EFFECTS_H
#define CONSOLE_EFFECTS_H

/* Standard 16-color VGA palette */
#define VGA_COLOR_BLACK         0x00
#define VGA_COLOR_BLUE          0x01
#define VGA_COLOR_GREEN         0x02
#define VGA_COLOR_CYAN          0x03
#define VGA_COLOR_RED           0x04
#define VGA_COLOR_MAGENTA       0x05
#define VGA_COLOR_BROWN         0x06
#define VGA_COLOR_LIGHT_GRAY    0x07
#define VGA_COLOR_DARK_GRAY     0x08
#define VGA_COLOR_LIGHT_BLUE    0x09
#define VGA_COLOR_LIGHT_GREEN   0x0A
#define VGA_COLOR_LIGHT_CYAN    0x0B
#define VGA_COLOR_LIGHT_RED     0x0C
#define VGA_COLOR_LIGHT_MAGENTA 0x0D
#define VGA_COLOR_YELLOW        0x0E
#define VGA_COLOR_WHITE         0x0F

#define VGA_COLOR_DEFAULT       VGA_COLOR_LIGHT_GRAY

unsigned char vga_make_color(unsigned char fg, unsigned char bg);
unsigned char get_color(void);
void set_color(unsigned char color);
void reset_color(void);
void print_color(const char *str, unsigned char color);

#endif