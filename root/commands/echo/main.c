#include "root/commands/orc.h"
#include "root/commands/echo/echo.h"

static int has_backtick(const char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '`') {
            return 1;
        }
    }
    return 0;
}

void echo_run(const char *args) {
    char output[512];
    char token[256];

    const char *p = cmd_skip_spaces(args);

    /* 1. No input provided: `echo` */
    if (*p == '\0') {
        echo_error(ECODE_INPUT_REQUIRED, 0);
        return;
    }

    /* 2. Does not start with an opening backtick */
    if (*p != '`') {
        if (has_backtick(p)) {
            /* e.g. `echo Hello, `World!`` */
            cmd_extract_token(p, token, sizeof(token));
            echo_error(ECODE_UNKNOWN_ARG, token);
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
            echo_error(ECODE_UNDEFINED_TERM, output);
        }
        return;
    }

    /* 3. Read string inside backticks */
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
        echo_error(ECODE_UNCLOSED_BACKTICK, 0);
        return;
    }

    output[out_len] = '\0';

    /* 5. Extra arguments after the closing backtick */
    p = cmd_skip_spaces(p);
    if (*p != '\0') {
        if (*p == '`') {
            /* e.g. `echo `Hello` `World`` */
            echo_error(ECODE_TOO_MANY_ARGS, 0);
        } else {
            /* e.g. `echo `Hello,` World!` */
            cmd_extract_token(p, token, sizeof(token));
            echo_error(ECODE_UNKNOWN_ARG, token);
        }
        return;
    }

    print(output);
    print("\n\n");
}