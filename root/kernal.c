#include "boot/coms/console.h"
#include "bin/console/effects.h"
#include "root/commands/orc.h"

typedef void (*command_fn)(const char *args);

struct command_entry {
    const char *name;
    command_fn handler;
};

static const struct command_entry commands[] = {
    { "help",   cmd_help   },
    { "echo",   cmd_echo   },
    { "cleans", cmd_cleans },
    { "exit",   cmd_exit   },
};

#define COMMAND_COUNT (int)(sizeof(commands) / sizeof(commands[0]))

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

    print("Welcome to Lanix (alpha v1.0.1)\n");
    print("Type `help` for help\n\n");

    while (1) {
        print(">>> ");
        read_line(input, sizeof(input));

        const char *trimmed = cmd_skip_spaces(input);
        if (*trimmed == '\0') {
            continue;
        }

        int handled = 0;
        for (int i = 0; i < COMMAND_COUNT; i++) {
            if (cmd_match(trimmed, commands[i].name, &args)) {
                commands[i].handler(args);
                handled = 1;
                break;
            }
        }

        if (!handled) {
            print_color("[EROR]", VGA_COLOR_LIGHT_RED);
            print(" The command `");
            print(trimmed);
            print("` is not a command!\n\n");
        }
    }
}