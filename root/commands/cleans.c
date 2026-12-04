#include "root/commands/orc.h"

void cmd_cleans(const char *args) {
    char token[256];
    const char *p = cmd_skip_spaces(args);

    if (*p != '\0') {
        cmd_extract_token(p, token, sizeof(token));
        cmd_print_error("`cleans` takes no arguments; unexpected", token);
        return;
    }

    clear_screen();
}