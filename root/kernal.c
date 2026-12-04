#include "boot/console.h"
#include "bin/console/effects.h"
#include "root/commands/basic.h"
#include "root/commands/echo/run.h"
#include "root/commands/help/run.h"

static char to_lower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c - 'A' + 'a');
    }
    return c;
}

static int cmd_match(const char *input, const char *cmd, const char **args_out) {
    int i = 0;
    while (cmd[i] != '\0') {
        if (to_lower(input[i]) != to_lower(cmd[i])) {
            return 0;
        }
        i++;
    }
    if (input[i] != '\0' && input[i] != ' ') {
        return 0;
    }
    if (args_out != 0) {
        *args_out = &input[i];
    }
    return 1;
}

void kmain(void) {
    char input[512];
    const char *args = 0;

    print("Welcome to Lanix (alpha v1.0pre-4)\n");
    print("Type `help` for help\n\n");

    while (1) {
        print(">>> ");
        read_line(input, sizeof(input));

        const char *trimmed = input;
        while (*trimmed == ' ') {
            trimmed++;
        }

        if (*trimmed == '\0') {
            continue;
        } else if (cmd_match(trimmed, "help", &args)) {
            help();
        } else if (cmd_match(trimmed, "echo", &args)) {
            echo(args);
        } else if (cmd_match(trimmed, "cleans", &args)) {
            cmd_cleans(args);
        } else if (cmd_match(trimmed, "exit", &args)) {
            cmd_exit(args);
        } else {
            print_color("[EROR]", VGA_COLOR_LIGHT_RED);
            print(" The command `");
            print(trimmed);
            print("` is not a command!\n\n");
        }
    }
}