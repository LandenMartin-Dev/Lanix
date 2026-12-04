#include "boot/console.h"
#include "bin/console/effects.h"
#include "root/commands/echo/run.h"

static void print_error(const char *msg, const char *detail) {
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

static const char *skip_spaces(const char *s) {
    while (*s == ' ') {
        s++;
    }
    return s;
}

static int has_backtick(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '`') {
            return 1;
        }
    }
    return 0;
}

static void extract_token(const char *s, char *out, int max_len) {
    int i = 0;
    while (s[i] != '\0' && s[i] != ' ' && i < max_len - 1) {
        out[i] = s[i];
        i++;
    }
    out[i] = '\0';
}

void echo(const char *args) {
    char output[512];
    char token[256];

    const char *p = skip_spaces(args);

    /* 1. No input provided: `echo` */
    if (*p == '\0') {
        print_error("Input required", 0);
        return;
    }

    /* 2. Does not start with an opening backtick */
    if (*p != '`') {
        if (has_backtick(p)) {
            /* e.g. `echo Hello, `World!`` */
            extract_token(p, token, sizeof(token));
            print_error("Unknown arg", token);
        } else {
            /* e.g. `echo Hello, World!` */
            int len = 0;
            while (p[len] != '\0' && len < (int)sizeof(output) - 1) {
                output[len] = p[len];
                len++;
            }
            while (len > 0 && output[len - 1] == ' ') {
                len--;
            }
            output[len] = '\0';
            print_error("Undefined term", output);
        }
        return;
    }

    /* 3. Read string inside backticks on the same line */
    p++;
    int out_len = 0;
    int closed = 0;

    while (*p != '\0') {
        if (*p == '`') {
            p++;
            closed = 1;
            break;
        }
        if (out_len < (int)sizeof(output) - 1) {
            output[out_len++] = *p;
        }
        p++;
    }

    /* 4. Missing closing backtick: `echo `Hello, World!` */
    if (!closed) {
        print_error("Unclosed backtick", 0);
        return;
    }

    output[out_len] = '\0';

    /* 5. Extra arguments after the closing backtick */
    p = skip_spaces(p);
    if (*p != '\0') {
        if (*p == '`') {
            /* e.g. `echo `Hello` `World`` */
            print_error("Too many arguments", 0);
        } else {
            /* e.g. `echo `Hello,` World!` */
            extract_token(p, token, sizeof(token));
            print_error("Unknown arg", token);
        }
        return;
    }

    print(output);
    print("\n\n");
}