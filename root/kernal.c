#include "boot/console.h"

void kmain(void) {
    char input[512];

    print("Welcome to Lanix (alpha v1.0pre-2)\n");

    while (1) {
        print(">>> ");
        read_line(input, sizeof(input));
        print(input);
        print("\n\n");
    }
}