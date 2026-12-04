#include "boot/console.h"
#include "bin/console/effects.h"
#include "root/commands/help.h"

static inline void outw(unsigned short port, unsigned short val) {
    __asm__ volatile ("outw %0, %1" : : "a"(val), "Nd"(port));
}

static int str_eq(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

static void cmd_exit(void) {
    print_color("Shutting down Lanix...\n", VGA_COLOR_LIGHT_RED);

    /* ACPI poweroff for QEMU / Bochs */
    outw(0x604, 0x2000);
    outw(0xB004, 0x2000);

    /* Halt CPU if hardware ACPI shutdown is unavailable */
    while (1) {
        __asm__ volatile ("cli; hlt");
    }
}

void kmain(void) {
    char input[512];

    print("Welcome to Lanix (alpha v1.0pre-3)\n");
    print("Type help for a list of commands.\n\n");

    while (1) {
        print(">>> ");
        read_line(input, sizeof(input));

        if (input[0] == '\0') {
            continue;
        } else if (str_eq(input, "help")) {
            cmd_help();
        } else if (str_eq(input, "cleans")) {
            clear_screen();
        } else if (str_eq(input, "exit")) {
            cmd_exit();
        } else {
            print_color("[EROR]", VGA_COLOR_LIGHT_RED);
            print(" The command `");
            print(input);
            print("` is not a command!\n\n");
        }
    }
}