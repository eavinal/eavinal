CC      := gcc
LD      := ld
AS      := nasm
CFLAGS  := -m32 -std=gnu11 -ffreestanding -fno-pie -fno-stack-protector \
           -fno-builtin -nostdlib -O2 -Wall -Wextra -mno-sse -mno-mmx
LDFLAGS := -m elf_i386 -T kernel/linker.ld -nostdlib -z noexecstack --no-warn-rwx-segments

BUILD   := build
C_SRCS  := $(wildcard kernel/*.c)
A_SRCS  := kernel/entry.asm kernel/interrupts.asm
OBJS    := $(BUILD)/entry.o $(BUILD)/interrupts.o \
           $(patsubst kernel/%.c,$(BUILD)/%.o,$(C_SRCS))

IMAGE   := $(BUILD)/eavinal.img
# Max kernel size: 128 sectors = 64 KiB (loaded at 0x10000-0x1ffff)
KERNEL_SECTORS := 128

.PHONY: all run clean

all: $(IMAGE)

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: kernel/%.c kernel/*.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: kernel/%.asm | $(BUILD)
	$(AS) -f elf32 $< -o $@

$(BUILD)/kernel.elf: $(OBJS) kernel/linker.ld
	$(LD) $(LDFLAGS) $(OBJS) -o $@

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf
	objcopy -O binary $< $@
	@size=$$(stat -c %s $@); max=$$(( $(KERNEL_SECTORS) * 512 )); \
	if [ $$size -gt $$max ]; then echo "kernel too big: $$size > $$max"; exit 1; fi

$(BUILD)/boot.bin: boot/boot.asm | $(BUILD)
	$(AS) -f bin -DKERNEL_SECTORS=$(KERNEL_SECTORS) $< -o $@

$(IMAGE): $(BUILD)/boot.bin $(BUILD)/kernel.bin
	dd if=/dev/zero of=$@ bs=512 count=2880 status=none
	dd if=$(BUILD)/boot.bin of=$@ conv=notrunc status=none
	dd if=$(BUILD)/kernel.bin of=$@ bs=512 seek=1 conv=notrunc status=none

run: $(IMAGE)
	qemu-system-i386 -drive format=raw,file=$(IMAGE)

clean:
	rm -rf $(BUILD)
