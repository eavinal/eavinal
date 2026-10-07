# eavinal OS

A tiny 32-bit x86 hobby operating system, written from scratch in C and assembly.

## Features

- **Custom bootloader** (`boot/boot.asm`): 512-byte MBR that loads the kernel
  with BIOS LBA reads, enables A20, sets up a GDT and enters protected mode.
- **Interrupts** (`kernel/idt.c`, `kernel/interrupts.asm`): IDT, remapped 8259 PIC,
  CPU exception handler with a kernel-panic screen.
- **Drivers**: VGA text console with scrolling and hardware cursor (`vga.c`),
  PIT timer at 100 Hz (`timer.c`), PS/2 keyboard with Shift/Caps Lock (`keyboard.c`).
- **Shell** (`kernel/shell.c`): `help`, `about`, `clear`, `echo`, `color`,
  `uptime`, `sleep`, `reboot`, `halt`.

## Build & run

Requirements: `gcc` (with 32-bit support), `binutils`, `nasm`, `make`, `qemu-system-i386`.

```sh
# Debian/Ubuntu
sudo apt install build-essential gcc-multilib nasm qemu-system-x86

make        # builds build/eavinal.img
make run    # boots it in QEMU
```

The image is a raw 1.44 MB disk image; it can also be written to a USB stick
and booted on a real PC in legacy BIOS (CSM) mode.

## Layout

```
boot/boot.asm          stage-1 bootloader (MBR)
kernel/entry.asm       kernel entry: zero .bss, set up stack, call kmain
kernel/linker.ld       links the kernel at 0x10000
kernel/kernel.c        kmain: initialises subsystems, starts the shell
kernel/*.c             drivers, interrupts, shell, string helpers
```

## Ideas for next steps

- Physical memory manager and paging
- Heap allocator (`kmalloc`)
- Simple filesystem (e.g. FAT12 on the boot disk)
- User mode and system calls
- Multitasking
