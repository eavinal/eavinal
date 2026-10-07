#ifndef VGA_H
#define VGA_H
#include <stdint.h>

void vga_init(void);
void vga_clear(void);
void vga_putc(char c);
void vga_puts(const char *s);
void vga_set_color(uint8_t fg, uint8_t bg);
void vga_put_dec(uint32_t n);
void vga_put_hex(uint32_t n);

enum {
    COLOR_BLACK, COLOR_BLUE, COLOR_GREEN, COLOR_CYAN, COLOR_RED,
    COLOR_MAGENTA, COLOR_BROWN, COLOR_LIGHT_GREY, COLOR_DARK_GREY,
    COLOR_LIGHT_BLUE, COLOR_LIGHT_GREEN, COLOR_LIGHT_CYAN, COLOR_LIGHT_RED,
    COLOR_LIGHT_MAGENTA, COLOR_YELLOW, COLOR_WHITE
};

#endif
