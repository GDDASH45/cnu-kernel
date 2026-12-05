# SPDX-License-Identifier: GPL-2.0-only

CC ?= gcc
AS ?= as
BUILD ?= ../build/kernel

CFLAGS ?= -std=gnu11 -O2 -Wall -Wextra -Werror \
	-ffreestanding -fno-stack-protector -fno-pic -fno-pie \
	-fno-asynchronous-unwind-tables -fno-unwind-tables \
	-m64 -mno-red-zone -mcmodel=small -I../include
ASFLAGS ?= --64

# Objects in this directory. Parent Makefiles recurse into this directory.
obj-y += boot.o
obj-y += main.o

.PHONY: all clean

all: $(addprefix $(BUILD)/,$(obj-y))

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: %.S | $(BUILD)
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -rf $(BUILD)
