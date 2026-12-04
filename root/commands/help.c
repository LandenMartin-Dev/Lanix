#include "boot/console.h"
#include "bin/console/effects.h"
#include "root/commands/help.h"

void cmd_help(void) {
    print_color("Lanix Commands:\n", VGA_COLOR_LIGHT_CYAN);
    print("  /help    - Show this command list\n");
    print("  /cleans  - Clear the terminal screen\n");
    print("  /exit    - Shut down Lanix\n\n");
}