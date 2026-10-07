#include "shell.h"
#include "vga.h"
#include "keyboard.h"
#include "timer.h"
#include "io.h"
#include "string.h"

#define LINE_MAX 128

static void cmd_help(const char *args);
static void cmd_clear(const char *args)  { (void)args; vga_clear(); }
static void cmd_echo(const char *args)   { vga_puts(args); vga_putc('\n'); }

static void cmd_about(const char *args) {
    (void)args;
    vga_puts("eavinal OS v0.1 - a tiny 32-bit x86 hobby operating system\n");
    vga_puts("Custom bootloader, protected mode, IDT/PIC, PIT timer,\n");
    vga_puts("PS/2 keyboard driver, VGA text console and this shell.\n");
}

static void cmd_uptime(const char *args) {
    (void)args;
    uint32_t secs = timer_ticks() / TIMER_HZ;
    vga_puts("Up ");
    vga_put_dec(secs / 60);
    vga_puts(" min ");
    vga_put_dec(secs % 60);
    vga_puts(" s\n");
}

static void cmd_color(const char *args) {
    static const struct { const char *name; uint8_t c; } colors[] = {
        {"white", COLOR_WHITE}, {"grey", COLOR_LIGHT_GREY},
        {"green", COLOR_LIGHT_GREEN}, {"cyan", COLOR_LIGHT_CYAN},
        {"red", COLOR_LIGHT_RED}, {"magenta", COLOR_LIGHT_MAGENTA},
        {"yellow", COLOR_YELLOW}, {"blue", COLOR_LIGHT_BLUE},
    };
    for (unsigned i = 0; i < sizeof(colors) / sizeof(colors[0]); i++) {
        if (strcmp(args, colors[i].name) == 0) {
            vga_set_color(colors[i].c, COLOR_BLACK);
            return;
        }
    }
    vga_puts("usage: color <white|grey|green|cyan|red|magenta|yellow|blue>\n");
}

static void cmd_sleep(const char *args) {
    uint32_t n = 0;
    while (*args >= '0' && *args <= '9') n = n * 10 + (*args++ - '0');
    timer_sleep(n * 1000);
}

static void cmd_reboot(const char *args) {
    (void)args;
    vga_puts("Rebooting...\n");
    while (inb(0x64) & 0x02) {}
    outb(0x64, 0xfe);                       /* pulse CPU reset line */
    for (;;) __asm__ volatile ("hlt");
}

static void cmd_halt(const char *args) {
    (void)args;
    vga_puts("System halted. It is now safe to turn off your computer.\n");
    outw(0x604, 0x2000);                    /* QEMU ACPI shutdown */
    for (;;) __asm__ volatile ("cli; hlt");
}

static const struct {
    const char *name;
    const char *help;
    void (*fn)(const char *args);
} commands[] = {
    {"help",   "show this help",               cmd_help},
    {"about",  "about this operating system",  cmd_about},
    {"clear",  "clear the screen",             cmd_clear},
    {"echo",   "print text",                   cmd_echo},
    {"color",  "change text color",            cmd_color},
    {"uptime", "time since boot",              cmd_uptime},
    {"sleep",  "wait N seconds",               cmd_sleep},
    {"reboot", "restart the machine",          cmd_reboot},
    {"halt",   "shut down",                    cmd_halt},
};
#define NCOMMANDS (sizeof(commands) / sizeof(commands[0]))

static void cmd_help(const char *args) {
    (void)args;
    vga_puts("Available commands:\n");
    for (unsigned i = 0; i < NCOMMANDS; i++) {
        vga_puts("  ");
        vga_puts(commands[i].name);
        for (int pad = 8 - (int)strlen(commands[i].name); pad > 0; pad--)
            vga_putc(' ');
        vga_puts(commands[i].help);
        vga_putc('\n');
    }
}

static void read_line(char *buf, int max) {
    int len = 0;
    for (;;) {
        char c = keyboard_getchar();
        if (c == '\n') {
            vga_putc('\n');
            buf[len] = 0;
            return;
        } else if (c == '\b') {
            if (len > 0) { len--; vga_putc('\b'); }
        } else if (c >= ' ' && len < max - 1) {
            buf[len++] = c;
            vga_putc(c);
        }
    }
}

static void execute(char *line) {
    while (*line == ' ') line++;
    if (!*line) return;

    char *args = line;
    while (*args && *args != ' ') args++;
    if (*args) *args++ = 0;
    while (*args == ' ') args++;

    for (unsigned i = 0; i < NCOMMANDS; i++) {
        if (strcmp(line, commands[i].name) == 0) {
            commands[i].fn(args);
            return;
        }
    }
    vga_puts("Unknown command: ");
    vga_puts(line);
    vga_puts(" (type 'help')\n");
}

void shell_run(void) {
    char line[LINE_MAX];
    for (;;) {
        vga_puts("eavinal> ");
        read_line(line, LINE_MAX);
        execute(line);
    }
}
