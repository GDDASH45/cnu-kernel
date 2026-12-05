/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef CNU_MULTIBOOT_H
#define CNU_MULTIBOOT_H

#include <stdint.h>

#define MULTIBOOT1_HEADER_MAGIC       0x1BADB002u
#define MULTIBOOT1_BOOTLOADER_MAGIC   0x2BADB002u
#define MULTIBOOT_INFO_FRAMEBUFFER    (1u << 12)
#define MULTIBOOT_FRAMEBUFFER_RGB     1u

typedef struct __attribute__((packed)) {
	uint32_t flags;
	uint32_t mem_lower;
	uint32_t mem_upper;
	uint32_t boot_device;
	uint32_t cmdline;
	uint32_t mods_count;
	uint32_t mods_addr;
	uint8_t syms[16];
	uint32_t mmap_length;
	uint32_t mmap_addr;
	uint32_t drives_length;
	uint32_t drives_addr;
	uint32_t config_table;
	uint32_t boot_loader_name;
	uint32_t apm_table;
	uint32_t vbe_control_info;
	uint32_t vbe_mode_info;
	uint16_t vbe_mode;
	uint16_t vbe_interface_seg;
	uint16_t vbe_interface_off;
	uint16_t vbe_interface_len;
	uint64_t framebuffer_addr;
	uint32_t framebuffer_pitch;
	uint32_t framebuffer_width;
	uint32_t framebuffer_height;
	uint8_t framebuffer_bpp;
	uint8_t framebuffer_type;
	union {
		struct __attribute__((packed)) {
			uint8_t red_position;
			uint8_t red_mask_size;
			uint8_t green_position;
			uint8_t green_mask_size;
			uint8_t blue_position;
			uint8_t blue_mask_size;
		} rgb;
		uint8_t indexed[6];
	} framebuffer_color;
} multiboot1_info_t;

#endif
