#include "vga.h"
#include "idt.h"
#include "timer.h"
#include "keyboard.h"
#include "shell.h"

void kmain(void) {
    vga_init();
    idt_init();
    timer_init();
    keyboard_init();
    __asm__ volatile ("sti");

    vga_set_color(COLOR_LIGHT_CYAN, COLOR_BLACK);
    vga_puts("Welcome to eavinal OS v0.1\n");
    vga_set_color(COLOR_LIGHT_GREY, COLOR_BLACK);
    vga_puts("Type 'help' for a list of commands.\n\n");

    shell_run();
}
