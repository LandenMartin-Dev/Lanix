#include "boot/coms/io.h"
#include "root/commands/orc.h"

void cmd_exit(const char *args) {
    char token[256];
    const char *p = cmd_skip_spaces(args);

    if (*p != '\0') {
        cmd_extract_token(p, token, sizeof(token));
        cmd_print_error("`exit` takes no arguments; invalid arg", token);
        return;
    }

    print_color("Shutting down Lanix...\n", VGA_COLOR_LIGHT_RED);

    /* ACPI poweroff for QEMU, Bochs, and VirtualBox */
    outw(0x604, 0x2000);
    outw(0xB004, 0x2000);
    outw(0x4004, 0x3400);

    /* Halt CPU if hardware ACPI shutdown is unavailable */
    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}