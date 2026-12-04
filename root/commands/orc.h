#ifndef COMMANDS_ORC_H
#define COMMANDS_ORC_H

#include "boot/coms/console.h"
#include "bin/console/effects.h"
#include "dev/ecodes.h"

/* Command handlers */
void cmd_help(const char *args);
void cmd_echo(const char *args);
void cmd_cleans(const char *args);
void cmd_exit(const char *args);

/* Shared command argument parsing and error reporting */
static inline const char *cmd_skip_spaces(const char *s) {
    while (*s == ' ') {
        s++;
    }
    return s;
}

static inline void cmd_extract_token(const char *s, char *out, int max_len) {
    int i = 0;
    while (s[i] != '\0' && s[i] != ' ' && i < max_len - 1) {
        out[i] = s[i];
        i++;
    }
    out[i] = '\0';
}

static inline void cmd_print_error(const char *msg, const char *detail) {
    print_color("[EROR]", VGA_COLOR_LIGHT_RED);
    print(" ");
    print(msg);
    if (detail != 0) {
        print(" `");
        print(detail);
        print("`");
    }
    print("\n\n");
}

#endif