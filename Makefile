# SPDX-License-Identifier: GPL-2.0-only

CC ?= gcc
AS ?= as
LD ?= ld
GRUB_FILE ?= grub-file
GRUB_MKRESCUE ?= grub-mkrescue
QEMU ?= qemu-system-x86_64

BUILD := build
ISO_ROOT := $(BUILD)/iso

CFLAGS := -std=gnu11 -O2 -Wall -Wextra -Werror \
	-ffreestanding -fno-stack-protector -fno-pic -fno-pie \
	-fno-asynchronous-unwind-tables -fno-unwind-tables \
	-m64 -mno-red-zone -mcmodel=small -I../include
ASFLAGS := --64
LDFLAGS := -m elf_x86_64 -nostdlib -z max-page-size=0x1000 -T linker.ld

# Directories are listed in obj-y and built recursively.
obj-y += kernel/

KERNEL_OBJECTS := $(BUILD)/kernel/boot.o $(BUILD)/kernel/main.o
KERNEL := $(BUILD)/cnu.elf

.PHONY: all kernel-build iso check run clean

all: $(KERNEL)

kernel-build:
	@set -e; for dir in $(filter %/,$(obj-y)); do \
		$(MAKE) -C $$dir BUILD=../$(BUILD)/$$(basename $$dir) CC="$(CC)" AS="$(AS)" CFLAGS="$(CFLAGS)" ASFLAGS="$(ASFLAGS)"; \
	done

$(KERNEL): kernel-build linker.ld
	$(LD) $(LDFLAGS) -o $@ $(KERNEL_OBJECTS)

check: $(KERNEL)
	$(GRUB_FILE) --is-x86-multiboot $<

iso: $(KERNEL) grub.cfg
	mkdir -p $(ISO_ROOT)/boot/grub
	cp $(KERNEL) $(ISO_ROOT)/boot/cnu.elf
	cp grub.cfg $(ISO_ROOT)/boot/grub/grub.cfg
	$(GRUB_MKRESCUE) -o $(BUILD)/cnu.iso $(ISO_ROOT)

run: iso
	$(QEMU) -m 256M -cdrom $(BUILD)/cnu.iso

clean:
	rm -rf $(BUILD)
	$(MAKE) -C kernel BUILD=../$(BUILD)/kernel clean
