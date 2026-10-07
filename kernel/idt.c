#include "idt.h"
#include "io.h"
#include "vga.h"

struct idt_entry {
    uint16_t base_lo;
    uint16_t sel;
    uint8_t  zero;
    uint8_t  flags;
    uint16_t base_hi;
} __attribute__((packed));

struct idt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

static struct idt_entry idt[256];
static struct idt_ptr idtp;
static irq_handler_t irq_handlers[16];

extern void idt_load(struct idt_ptr *p);

#define DECL(n) extern void isr##n(void);
DECL(0) DECL(1) DECL(2) DECL(3) DECL(4) DECL(5) DECL(6) DECL(7)
DECL(8) DECL(9) DECL(10) DECL(11) DECL(12) DECL(13) DECL(14) DECL(15)
DECL(16) DECL(17) DECL(18) DECL(19) DECL(20) DECL(21) DECL(22) DECL(23)
DECL(24) DECL(25) DECL(26) DECL(27) DECL(28) DECL(29) DECL(30) DECL(31)
#undef DECL
#define DECL(n) extern void irq##n(void);
DECL(0) DECL(1) DECL(2) DECL(3) DECL(4) DECL(5) DECL(6) DECL(7)
DECL(8) DECL(9) DECL(10) DECL(11) DECL(12) DECL(13) DECL(14) DECL(15)
#undef DECL

static void (*const isrs[32])(void) = {
    isr0, isr1, isr2, isr3, isr4, isr5, isr6, isr7,
    isr8, isr9, isr10, isr11, isr12, isr13, isr14, isr15,
    isr16, isr17, isr18, isr19, isr20, isr21, isr22, isr23,
    isr24, isr25, isr26, isr27, isr28, isr29, isr30, isr31,
};
static void (*const irqs[16])(void) = {
    irq0, irq1, irq2, irq3, irq4, irq5, irq6, irq7,
    irq8, irq9, irq10, irq11, irq12, irq13, irq14, irq15,
};

static const char *const exception_names[32] = {
    "Division by zero", "Debug", "Non-maskable interrupt", "Breakpoint",
    "Overflow", "Bound range exceeded", "Invalid opcode", "Device not available",
    "Double fault", "Coprocessor segment overrun", "Invalid TSS",
    "Segment not present", "Stack-segment fault", "General protection fault",
    "Page fault", "Reserved", "x87 floating-point exception",
    "Alignment check", "Machine check", "SIMD floating-point exception",
    "Virtualization exception", "Control protection exception",
    "Reserved", "Reserved", "Reserved", "Reserved", "Reserved", "Reserved",
    "Hypervisor injection exception", "VMM communication exception",
    "Security exception", "Reserved",
};

static void idt_set_gate(int n, uint32_t base) {
    idt[n].base_lo = base & 0xffff;
    idt[n].base_hi = base >> 16;
    idt[n].sel = 0x08;
    idt[n].zero = 0;
    idt[n].flags = 0x8e;        /* present, ring 0, 32-bit interrupt gate */
}

/* Remap the 8259 PICs so IRQs 0-15 land on vectors 32-47. */
static void pic_remap(void) {
    outb(0x20, 0x11); io_wait();
    outb(0xa0, 0x11); io_wait();
    outb(0x21, 0x20); io_wait();
    outb(0xa1, 0x28); io_wait();
    outb(0x21, 0x04); io_wait();
    outb(0xa1, 0x02); io_wait();
    outb(0x21, 0x01); io_wait();
    outb(0xa1, 0x01); io_wait();
    outb(0x21, 0x00);
    outb(0xa1, 0x00);
}

void idt_init(void) {
    idtp.limit = sizeof(idt) - 1;
    idtp.base = (uint32_t)&idt;
    for (int i = 0; i < 32; i++) idt_set_gate(i, (uint32_t)isrs[i]);
    pic_remap();
    for (int i = 0; i < 16; i++) idt_set_gate(32 + i, (uint32_t)irqs[i]);
    idt_load(&idtp);
}

void irq_install_handler(int irq, irq_handler_t handler) {
    irq_handlers[irq] = handler;
}

void isr_handler(struct regs *r) {
    vga_set_color(COLOR_WHITE, COLOR_RED);
    vga_puts("\n*** KERNEL PANIC: ");
    vga_puts(exception_names[r->int_no]);
    vga_puts(" (vector ");
    vga_put_dec(r->int_no);
    vga_puts(", error ");
    vga_put_hex(r->err_code);
    vga_puts(") at eip ");
    vga_put_hex(r->eip);
    vga_puts(" ***\n");
    for (;;) __asm__ volatile ("cli; hlt");
}

void irq_handler(struct regs *r) {
    int irq = r->int_no - 32;
    if (irq_handlers[irq]) irq_handlers[irq](r);
    if (irq >= 8) outb(0xa0, 0x20);
    outb(0x20, 0x20);
}
