#include "boot/coms/console.h"
#include "boot/coms/io.h"
#include "bin/console/effects.h"

extern void boot_main(void);

static void enable_cursor(void) {
    /* Lock 16-scanline character cell height (0..15) */
    outb(0x3D4, 0x09);
    outb(0x3D5, (inb(0x3D5) & 0xE0) | 15);

    /* Set underline cursor on scanlines 14..15 */
    outb(0x3D4, 0x0A);
    outb(0x3D5, (inb(0x3D5) & 0xC0) | 14);
    outb(0x3D4, 0x0B);
    outb(0x3D5, (inb(0x3D5) & 0xE0) | 15);
}

void boot_init(void) {
    reset_color();
    clear_screen();
    enable_cursor();
    boot_main();
}