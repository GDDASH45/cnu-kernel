/* SPDX-License-Identifier: GPL-2.0-only */

#include <cnu/drivers/video/framebuffer.h>

#define CNU_FB_ADDRESS_LIMIT 0x100000000ull

typedef struct {
	volatile uint8_t *memory;
	uint32_t width;
	uint32_t height;
	uint32_t pitch;
	uint8_t red_position;
	uint8_t red_size;
	uint8_t green_position;
	uint8_t green_size;
	uint8_t blue_position;
	uint8_t blue_size;
	int ready;
} cnu_framebuffer_t;

static cnu_framebuffer_t framebuffer;

static uint32_t channel_value(uint8_t value, uint8_t position,
			      uint8_t size)
{
	uint32_t maximum;
	uint32_t scaled;

	if (size == 0 || size > 8 || position >= 32 ||
	    (uint32_t)position + size > 32)
		return 0;

	maximum = (1u << size) - 1u;
	scaled = ((uint32_t)value * maximum + 127u) / 255u;
	return scaled << position;
}

cnu_fb_status_t cnu_fb_init(const multiboot1_info_t *info)
{
	uint64_t address;
	uint64_t bytes;
	uint8_t red_size;
	uint8_t green_size;
	uint8_t blue_size;

	framebuffer.ready = 0;

	if (info == 0)
		return CNU_FB_NO_MULTIBOOT_INFO;

	if ((info->flags & MULTIBOOT_INFO_FRAMEBUFFER) == 0)
		return CNU_FB_NOT_PROVIDED;

	if (info->framebuffer_type != MULTIBOOT_FRAMEBUFFER_RGB ||
	    info->framebuffer_bpp != 32)
		return CNU_FB_UNSUPPORTED_FORMAT;

	if (info->framebuffer_width == 0 ||
	    info->framebuffer_height == 0 ||
	    info->framebuffer_pitch == 0 ||
	    (info->framebuffer_pitch & 3u) != 0 ||
	    info->framebuffer_pitch < info->framebuffer_width * 4u)
		return CNU_FB_INVALID_LAYOUT;

	red_size = info->framebuffer_color.rgb.red_mask_size;
	green_size = info->framebuffer_color.rgb.green_mask_size;
	blue_size = info->framebuffer_color.rgb.blue_mask_size;

	if (red_size == 0 || red_size > 8 ||
	    green_size == 0 || green_size > 8 ||
	    blue_size == 0 || blue_size > 8 ||
	    (uint32_t)info->framebuffer_color.rgb.red_position + red_size > 32 ||
	    (uint32_t)info->framebuffer_color.rgb.green_position + green_size > 32 ||
	    (uint32_t)info->framebuffer_color.rgb.blue_position + blue_size > 32)
		return CNU_FB_UNSUPPORTED_FORMAT;

	address = info->framebuffer_addr;
	bytes = (uint64_t)info->framebuffer_pitch * info->framebuffer_height;

	/*
	 * The bootstrap currently identity-maps physical addresses below 4 GiB.
	 * Reject framebuffers outside that mapping rather than touching them.
	 */
	if (address >= CNU_FB_ADDRESS_LIMIT ||
	    bytes > CNU_FB_ADDRESS_LIMIT - address)
		return CNU_FB_OUT_OF_RANGE;

	framebuffer.memory = (volatile uint8_t *)(uintptr_t)address;
	framebuffer.width = info->framebuffer_width;
	framebuffer.height = info->framebuffer_height;
	framebuffer.pitch = info->framebuffer_pitch;
	framebuffer.red_position = info->framebuffer_color.rgb.red_position;
	framebuffer.red_size = red_size;
	framebuffer.green_position = info->framebuffer_color.rgb.green_position;
	framebuffer.green_size = green_size;
	framebuffer.blue_position = info->framebuffer_color.rgb.blue_position;
	framebuffer.blue_size = blue_size;
	framebuffer.ready = 1;

	cnu_fb_clear(0x000000u);
	return CNU_FB_OK;
}

void cnu_fb_put_pixel(uint32_t x, uint32_t y, uint32_t rgb)
{
	volatile uint32_t *pixel;
	uint8_t red;
	uint8_t green;
	uint8_t blue;
	uint32_t value;

	if (!framebuffer.ready || x >= framebuffer.width ||
	    y >= framebuffer.height)
		return;

	red = (uint8_t)(rgb >> 16);
	green = (uint8_t)(rgb >> 8);
	blue = (uint8_t)rgb;

	value = channel_value(red, framebuffer.red_position,
			      framebuffer.red_size) |
		channel_value(green, framebuffer.green_position,
			      framebuffer.green_size) |
		channel_value(blue, framebuffer.blue_position,
			      framebuffer.blue_size);

	pixel = (volatile uint32_t *)(framebuffer.memory +
		(uint64_t)y * framebuffer.pitch + (uint64_t)x * 4u);
	*pixel = value;
}

void cnu_fb_clear(uint32_t rgb)
{
	uint32_t x;
	uint32_t y;

	if (!framebuffer.ready)
		return;

	for (y = 0; y < framebuffer.height; ++y)
		for (x = 0; x < framebuffer.width; ++x)
			cnu_fb_put_pixel(x, y, rgb);
}

uint32_t cnu_fb_width(void)
{
	return framebuffer.ready ? framebuffer.width : 0;
}

uint32_t cnu_fb_height(void)
{
	return framebuffer.ready ? framebuffer.height : 0;
}

int cnu_fb_available(void)
{
	return framebuffer.ready;
}
