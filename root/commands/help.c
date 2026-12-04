#include "root/commands/orc.h"

void cmd_help(const char *args) {
    char token[256];
    const char *p = cmd_skip_spaces(args);

    if (*p != '\0') {
        cmd_extract_token(p, token, sizeof(token));
        cmd_print_error("`help` takes no arguments; unexpected", token);
        return;
    }

    print_color("Commands:\n", VGA_COLOR_LIGHT_CYAN);
    print("  help          - Show this command list\n");
    print("  echo `<text>` - Print text inside backticks\n");
    print("  cleans        - Clear the terminal screen\n");
    print("  exit          - Shut down Lanix\n\n");
}