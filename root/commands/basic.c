#include "boot/console.h"
#include "bin/console/effects.h"
#include "root/commands/basic.h"

static inline void outw(unsigned short port, unsigned short val) {
    __asm__ volatile ("outw %0, %1" : : "a"(val), "Nd"(port));
}

static const char *skip_spaces(const char *s) {
    while (*s == ' ') {
        s++;
    }
    return s;
}

static void extract_token(const char *s, char *out, int max_len) {
    int i = 0;
    while (s[i] != '\0' && s[i] != ' ' && i < max_len - 1) {
        out[i] = s[i];
        i++;
    }
    out[i] = '\0';
}

static void print_basic_error(const char *msg, const char *detail) {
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

void cmd_cleans(const char *args) {
    char token[256];
    const char *p = skip_spaces(args);

    if (*p != '\0') {
        extract_token(p, token, sizeof(token));
        print_basic_error("`cleans` takes no arguments; unexpected", token);
        return;
    }

    clear_screen();
}

void cmd_exit(const char *args) {
    char token[256];
    const char *p = skip_spaces(args);

    if (*p != '\0') {
        extract_token(p, token, sizeof(token));
        print_basic_error("`exit` takes no arguments; invalid arg", token);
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