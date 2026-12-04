#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH   80
#define VGA_HEIGHT  25
#define VGA_COLOR   0x07

static volatile unsigned short *const vga_buffer = (volatile unsigned short *)VGA_ADDRESS;
static int cursor_x = 0;
static int cursor_y = 0;

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static void enable_cursor(void) {
    outb(0x3D4, 0x0A);
    outb(0x3D5, (inb(0x3D5) & 0xC0) | 14);
    outb(0x3D4, 0x0B);
    outb(0x3D5, (inb(0x3D5) & 0xE0) | 15);
}

static void update_cursor(void) {
    unsigned short pos = (unsigned short)(cursor_y * VGA_WIDTH + cursor_x);
    outb(0x3D4, 0x0F);
    outb(0x3D5, (unsigned char)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (unsigned char)((pos >> 8) & 0xFF));
}

static void clear_screen(void) {
    unsigned short blank = (unsigned short)' ' | ((unsigned short)VGA_COLOR << 8);
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = blank;
    }
    cursor_x = 0;
    cursor_y = 0;
    update_cursor();
}

static void scroll(void) {
    if (cursor_y < VGA_HEIGHT) {
        return;
    }

    for (int y = 1; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            vga_buffer[(y - 1) * VGA_WIDTH + x] = vga_buffer[y * VGA_WIDTH + x];
        }
    }

    unsigned short blank = (unsigned short)' ' | ((unsigned short)VGA_COLOR << 8);
    for (int x = 0; x < VGA_WIDTH; x++) {
        vga_buffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = blank;
    }

    cursor_y = VGA_HEIGHT - 1;
}

static void putchar(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
            vga_buffer[cursor_y * VGA_WIDTH + cursor_x] =
                (unsigned short)' ' | ((unsigned short)VGA_COLOR << 8);
        }
    } else {
        vga_buffer[cursor_y * VGA_WIDTH + cursor_x] =
            (unsigned short)(unsigned char)c | ((unsigned short)VGA_COLOR << 8);
        cursor_x++;
        if (cursor_x >= VGA_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }

    scroll();
    update_cursor();
}

static void print(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        putchar(str[i]);
    }
}

/* US QWERTY Scancode Set 1 Tables */
static const char scancode_normal[128] = {
    [0x02] = '1', [0x03] = '2', [0x04] = '3', [0x05] = '4', [0x06] = '5',
    [0x07] = '6', [0x08] = '7', [0x09] = '8', [0x0A] = '9', [0x0B] = '0',
    [0x0C] = '-', [0x0D] = '=', [0x0E] = '\b',
    [0x10] = 'q', [0x11] = 'w', [0x12] = 'e', [0x13] = 'r', [0x14] = 't',
    [0x15] = 'y', [0x16] = 'u', [0x17] = 'i', [0x18] = 'o', [0x19] = 'p',
    [0x1A] = '[', [0x1B] = ']', [0x1C] = '\n',
    [0x1E] = 'a', [0x1F] = 's', [0x20] = 'd', [0x21] = 'f', [0x22] = 'g',
    [0x23] = 'h', [0x24] = 'j', [0x25] = 'k', [0x26] = 'l', [0x27] = ';',
    [0x28] = '\'', [0x29] = '`', [0x2B] = '\\',
    [0x2C] = 'z', [0x2D] = 'x', [0x2E] = 'c', [0x2F] = 'v', [0x30] = 'b',
    [0x31] = 'n', [0x32] = 'm', [0x33] = ',', [0x34] = '.', [0x35] = '/',
    [0x37] = '*', [0x39] = ' '
};

static const char scancode_shift[128] = {
    [0x02] = '!', [0x03] = '@', [0x04] = '#', [0x05] = '$', [0x06] = '%',
    [0x07] = '^', [0x08] = '&', [0x09] = '*', [0x0A] = '(', [0x0B] = ')',
    [0x0C] = '_', [0x0D] = '+', [0x0E] = '\b',
    [0x10] = 'Q', [0x11] = 'W', [0x12] = 'E', [0x13] = 'R', [0x14] = 'T',
    [0x15] = 'Y', [0x16] = 'U', [0x17] = 'I', [0x18] = 'O', [0x19] = 'P',
    [0x1A] = '{', [0x1B] = '}', [0x1C] = '\n',
    [0x1E] = 'A', [0x1F] = 'S', [0x20] = 'D', [0x21] = 'F', [0x22] = 'G',
    [0x23] = 'H', [0x24] = 'J', [0x25] = 'K', [0x26] = 'L', [0x27] = ':',
    [0x28] = '"', [0x29] = '~', [0x2B] = '|',
    [0x2C] = 'Z', [0x2D] = 'X', [0x2E] = 'C', [0x2F] = 'V', [0x30] = 'B',
    [0x31] = 'N', [0x32] = 'M', [0x33] = '<', [0x34] = '>', [0x35] = '?',
    [0x37] = '*', [0x39] = ' '
};

static char get_char(void) {
    static int shift_held = 0;
    static int caps_lock = 0;
    static int extended = 0;

    while (1) {
        unsigned char status = inb(0x64);
        if (!(status & 0x01) || (status & 0x20)) {
            continue;
        }

        unsigned char sc = inb(0x60);

        if (sc == 0xE0) {
            extended = 1;
            continue;
        }
        if (extended) {
            extended = 0;
            continue;
        }

        /* Shift key press / release */
        if (sc == 0x2A || sc == 0x36) {
            shift_held = 1;
            continue;
        }
        if (sc == 0xAA || sc == 0xB6) {
            shift_held = 0;
            continue;
        }

        /* Caps Lock toggle */
        if (sc == 0x3A) {
            caps_lock = !caps_lock;
            continue;
        }

        /* Ignore key release events */
        if (sc & 0x80) {
            continue;
        }

        char c = shift_held ? scancode_shift[sc] : scancode_normal[sc];
        if (c == 0) {
            continue;
        }

        /* Apply Caps Lock to alphabetic characters */
        if (caps_lock) {
            if (c >= 'a' && c <= 'z') {
                c = (char)(c - 'a' + 'A');
            } else if (c >= 'A' && c <= 'Z') {
                c = (char)(c - 'A' + 'a');
            }
        }

        return c;
    }
}

static void read_line(char *buffer, int max_len) {
    int len = 0;

    while (1) {
        char c = get_char();

        if (c == '\n') {
            buffer[len] = '\0';
            putchar('\n');
            return;
        } else if (c == '\b') {
            if (len > 0) {
                len--;
                putchar('\b');
            }
        } else if (len < max_len - 1) {
            buffer[len++] = c;
            putchar(c);
        }
    }
}

void kmain(void) {
    char input[256];

    clear_screen();
    enable_cursor();

    print("Welcome to Lanix (alpha v1.0pre-1)\n");

    while (1) {
        print(">>> ");
        read_line(input, sizeof(input));
        print(input);
        print("\n\n");
    }
}