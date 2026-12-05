/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef CNU_DRIVERS_VIDEO_FRAMEBUFFER_H
#define CNU_DRIVERS_VIDEO_FRAMEBUFFER_H

#include <stdint.h>
#include <cnu/multiboot.h>

typedef enum {
	CNU_FB_OK = 0,
	CNU_FB_NO_MULTIBOOT_INFO,
	CNU_FB_NOT_PROVIDED,
	CNU_FB_UNSUPPORTED_FORMAT,
	CNU_FB_INVALID_LAYOUT,
	CNU_FB_OUT_OF_RANGE
} cnu_fb_status_t;

cnu_fb_status_t cnu_fb_init(const multiboot1_info_t *info);
void cnu_fb_clear(uint32_t rgb);
void cnu_fb_put_pixel(uint32_t x, uint32_t y, uint32_t rgb);
uint32_t cnu_fb_width(void);
uint32_t cnu_fb_height(void);
int cnu_fb_available(void);

#endif
