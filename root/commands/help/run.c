#include "boot/console.h"
#include "bin/console/effects.h"
#include "root/commands/help/run.h"

void help(void) {
    print_color("Commands:\n", VGA_COLOR_LIGHT_CYAN);
    print("  help          - Show this command list\n");
    print("  echo `<text>` - Print text inside backticks\n");
    print("  cleans        - Clear the terminal screen\n");
    print("  exit          - Shut down Lanix\n\n");
}