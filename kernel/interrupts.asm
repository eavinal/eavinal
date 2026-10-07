; Interrupt stubs: CPU exceptions 0-31 and hardware IRQs 0-15 (vectors 32-47)
[bits 32]
section .note.GNU-stack noalloc noexec nowrite progbits
section .text
extern isr_handler
extern irq_handler

%macro ISR_NOERR 1
global isr%1
isr%1:
    push dword 0
    push dword %1
    jmp isr_common
%endmacro

%macro ISR_ERR 1
global isr%1
isr%1:
    push dword %1
    jmp isr_common
%endmacro

%macro IRQ 1
global irq%1
irq%1:
    push dword 0
    push dword (32 + %1)
    jmp irq_common
%endmacro

ISR_NOERR 0
ISR_NOERR 1
ISR_NOERR 2
ISR_NOERR 3
ISR_NOERR 4
ISR_NOERR 5
ISR_NOERR 6
ISR_NOERR 7
ISR_ERR   8
ISR_NOERR 9
ISR_ERR   10
ISR_ERR   11
ISR_ERR   12
ISR_ERR   13
ISR_ERR   14
ISR_NOERR 15
ISR_NOERR 16
ISR_ERR   17
ISR_NOERR 18
ISR_NOERR 19
ISR_NOERR 20
ISR_ERR   21
%assign i 22
%rep 10
ISR_NOERR i
%assign i i+1
%endrep

%assign i 0
%rep 16
IRQ i
%assign i i+1
%endrep

%macro COMMON 2
%1:
    pusha
    push ds
    push es
    push fs
    push gs
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    push esp                    ; struct regs *
    call %2
    add esp, 4
    pop gs
    pop fs
    pop es
    pop ds
    popa
    add esp, 8                  ; int_no, err_code
    iret
%endmacro

COMMON isr_common, isr_handler
COMMON irq_common, irq_handler

global idt_load
idt_load:
    mov eax, [esp + 4]
    lidt [eax]
    ret
