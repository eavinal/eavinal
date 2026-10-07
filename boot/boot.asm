; eavinal OS - stage 1 bootloader (MBR, 512 bytes)
; Loads the kernel from disk to 0x10000, enables A20, switches to
; 32-bit protected mode and jumps to the kernel entry point.

[org 0x7c00]
[bits 16]

KERNEL_SEG  equ 0x1000          ; kernel loaded at 0x1000:0000 = 0x10000
%ifndef KERNEL_SECTORS
%define KERNEL_SECTORS 64
%endif

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00
    sti
    mov [boot_drive], dl

    mov si, msg_loading
    call print

    ; Read kernel one sector at a time with INT 13h extensions (LBA)
    mov cx, KERNEL_SECTORS
.read:
    mov si, dap
    mov ah, 0x42
    mov dl, [boot_drive]
    int 0x13
    jc disk_error
    add word [dap.segment], 0x20  ; advance 512 bytes
    inc dword [dap.lba]
    loop .read

    ; Enable A20 via the fast A20 gate
    in al, 0x92
    or al, 2
    and al, 0xfe
    out 0x92, al

    cli
    lgdt [gdt_desc]
    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp CODE_SEL:pm_entry

disk_error:
    mov si, msg_disk
    call print
.hang:
    hlt
    jmp .hang

print:                          ; print zero-terminated string at DS:SI
    lodsb
    or al, al
    jz .done
    mov ah, 0x0e
    int 0x10
    jmp print
.done:
    ret

[bits 32]
pm_entry:
    mov ax, DATA_SEL
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000
    jmp 0x10000

; ---------------------------------------------------------------- data
boot_drive: db 0
msg_loading: db "Loading eavinal OS...", 13, 10, 0
msg_disk:    db "Disk read error!", 0

align 4
dap:                            ; disk address packet
    db 0x10, 0
    dw 1                        ; sectors per transfer
    dw 0                        ; offset
.segment: dw KERNEL_SEG
.lba: dd 1, 0                   ; kernel starts right after the MBR

gdt:
    dq 0
    dq 0x00cf9a000000ffff       ; code: base 0, limit 4G, ring 0
    dq 0x00cf92000000ffff       ; data: base 0, limit 4G, ring 0
gdt_end:
gdt_desc:
    dw gdt_end - gdt - 1
    dd gdt

CODE_SEL equ 0x08
DATA_SEL equ 0x10

times 510 - ($ - $$) db 0
dw 0xaa55
