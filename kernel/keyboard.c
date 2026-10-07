#include "keyboard.h"
#include "idt.h"
#include "io.h"

#define BUF_SIZE 128

static volatile char buffer[BUF_SIZE];
static volatile unsigned head, tail;
static int shift, caps;

/* US QWERTY scancode set 1 */
static const char keymap[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0, 'a','s','d','f','g','h','j','k','l',';','\'','`',
    0, '\\','z','x','c','v','b','n','m',',','.','/', 0,
    '*', 0, ' ',
};
static const char keymap_shift[128] = {
    0, 27, '!','@','#','$','%','^','&','*','(',')','_','+','\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',
    0, 'A','S','D','F','G','H','J','K','L',':','"','~',
    0, '|','Z','X','C','V','B','N','M','<','>','?', 0,
    '*', 0, ' ',
};

static void keyboard_callback(struct regs *r) {
    (void)r;
    uint8_t sc = inb(0x60);

    if (sc == 0x2a || sc == 0x36) { shift = 1; return; }
    if (sc == 0xaa || sc == 0xb6) { shift = 0; return; }
    if (sc == 0x3a) { caps = !caps; return; }
    if (sc & 0x80) return;                  /* key release */

    char c = shift ? keymap_shift[sc] : keymap[sc];
    if (caps && c >= 'a' && c <= 'z') c -= 32;
    else if (caps && c >= 'A' && c <= 'Z') c += 32;
    if (!c) return;

    unsigned next = (head + 1) % BUF_SIZE;
    if (next != tail) {
        buffer[head] = c;
        head = next;
    }
}

void keyboard_init(void) {
    irq_install_handler(1, keyboard_callback);
}

char keyboard_getchar(void) {
    while (head == tail) __asm__ volatile ("hlt");
    char c = buffer[tail];
    tail = (tail + 1) % BUF_SIZE;
    return c;
}
