#include "timer.h"
#include "idt.h"
#include "io.h"

static volatile uint32_t ticks;

static void timer_callback(struct regs *r) {
    (void)r;
    ticks++;
}

void timer_init(void) {
    uint32_t divisor = 1193182 / TIMER_HZ;
    irq_install_handler(0, timer_callback);
    outb(0x43, 0x36);                       /* channel 0, lo/hi, mode 3 */
    outb(0x40, divisor & 0xff);
    outb(0x40, divisor >> 8);
}

uint32_t timer_ticks(void) { return ticks; }

void timer_sleep(uint32_t ms) {
    uint32_t end = ticks + (ms * TIMER_HZ + 999) / 1000;
    while (ticks < end) __asm__ volatile ("hlt");
}
