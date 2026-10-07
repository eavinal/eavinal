#include "vga.h"
#include "io.h"
#include "string.h"

#define VGA_WIDTH  80
#define VGA_HEIGHT 25

static volatile uint16_t *const vga = (uint16_t *)0xb8000;
static int row, col;
static uint8_t color = COLOR_LIGHT_GREY | (COLOR_BLACK << 4);

static void update_cursor(void) {
    uint16_t pos = row * VGA_WIDTH + col;
    outb(0x3d4, 0x0f); outb(0x3d5, pos & 0xff);
    outb(0x3d4, 0x0e); outb(0x3d5, pos >> 8);
}

static void scroll(void) {
    for (int i = 0; i < (VGA_HEIGHT - 1) * VGA_WIDTH; i++)
        vga[i] = vga[i + VGA_WIDTH];
    for (int i = 0; i < VGA_WIDTH; i++)
        vga[(VGA_HEIGHT - 1) * VGA_WIDTH + i] = ' ' | (color << 8);
    row = VGA_HEIGHT - 1;
}

void vga_set_color(uint8_t fg, uint8_t bg) { color = fg | (bg << 4); }

void vga_clear(void) {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
        vga[i] = ' ' | (color << 8);
    row = col = 0;
    update_cursor();
}

void vga_init(void) { vga_clear(); }

void vga_putc(char c) {
    if (c == '\n') {
        col = 0; row++;
    } else if (c == '\b') {
        if (col > 0) col--;
        else if (row > 0) { row--; col = VGA_WIDTH - 1; }
        vga[row * VGA_WIDTH + col] = ' ' | (color << 8);
    } else if (c == '\t') {
        col = (col + 4) & ~3;
    } else {
        vga[row * VGA_WIDTH + col] = (uint8_t)c | (color << 8);
        col++;
    }
    if (col >= VGA_WIDTH) { col = 0; row++; }
    if (row >= VGA_HEIGHT) scroll();
    update_cursor();
}

void vga_puts(const char *s) { while (*s) vga_putc(*s++); }

void vga_put_dec(uint32_t n) {
    char buf[11];
    int i = 10;
    buf[i] = 0;
    do { buf[--i] = '0' + n % 10; n /= 10; } while (n);
    vga_puts(&buf[i]);
}

void vga_put_hex(uint32_t n) {
    const char *digits = "0123456789abcdef";
    vga_puts("0x");
    for (int i = 28; i >= 0; i -= 4) vga_putc(digits[(n >> i) & 0xf]);
}
