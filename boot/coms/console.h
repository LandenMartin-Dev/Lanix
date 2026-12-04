#ifndef BOOT_COMS_CONSOLE_H
#define BOOT_COMS_CONSOLE_H

#include "bin/console/effects.h"

void clear_screen(void);
void putchar(char c);
void print(const char *str);
char get_char(void);
void read_line(char *buffer, int max_len);

#endif