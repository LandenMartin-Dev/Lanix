#ifndef BOOT_CONSOLE_H
#define BOOT_CONSOLE_H

#define VGA_COLOR_DEFAULT 0x07
#define VGA_COLOR_CYAN    0x0B
#define VGA_COLOR_GREEN   0x0A
#define VGA_COLOR_RED     0x0C

void clear_screen(void);
void putchar(char c);
void print(const char *str);
void print_color(const char *str, unsigned char color);
char get_char(void);
void read_line(char *buffer, int max_len);

#endif