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
	-m64 -mno-red-zone -mcmodel=small -Iinclude
ASFLAGS := --64
LDFLAGS := -m elf_x86_64 -nostdlib -z max-page-size=0x1000 -T linker.ld

# Subdirectory Makefiles contain only obj-y declarations.
obj-y :=
include kernel/Makefile
KERNEL_OBJECTS := $(addprefix $(BUILD)/kernel/,$(obj-y))

obj-y :=
include drivers/Makefile

obj-y :=
include drivers/audio/Makefile
AUDIO_OBJECTS := $(filter-out %/,$(obj-y))

obj-y :=
include drivers/audio/hda/Makefile
HDA_OBJECTS := $(obj-y)

obj-y :=
include drivers/video/Makefile

obj-y :=
include drivers/video/framebuffer/Makefile
FRAMEBUFFER_OBJECTS := $(addprefix $(BUILD)/drivers/video/framebuffer/,$(obj-y))

DRIVER_OBJECTS := $(addprefix $(BUILD)/drivers/audio/,$(AUDIO_OBJECTS))
DRIVER_OBJECTS += $(addprefix $(BUILD)/drivers/audio/hda/,$(HDA_OBJECTS))
DRIVER_OBJECTS += $(FRAMEBUFFER_OBJECTS)

KERNEL_OBJECTS += $(DRIVER_OBJECTS)
KERNEL := $(BUILD)/cnu.elf

.PHONY: all iso check run clean

all: $(KERNEL)

$(KERNEL): $(KERNEL_OBJECTS) linker.ld
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -o $@ $(KERNEL_OBJECTS)

$(BUILD)/%.o: %.S
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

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
