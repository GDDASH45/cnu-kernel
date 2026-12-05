/* SPDX-License-Identifier: GPL-2.0-only */

#include <stdint.h>

#include <cnu/multiboot.h>
#include <cnu/initcall.h>
#include <cnu/printk.h>
#include <cnu/drivers/video/framebuffer.h>

static int cnu_core_init(void)
{
	cnu_log("CNU: core initialization callback executed\n");
	return 0;
}

core_initcall(cnu_core_init);

static void console_hex(uint32_t value)
{
	static const char digits[] = "0123456789ABCDEF";
	char output[9];
	int shift;

	for (shift = 28; shift >= 0; shift -= 4)
		output[(28 - shift) / 4] = digits[(value >> shift) & 0x0F];

	output[8] = '\0';
	cnu_log(output);
}

__attribute__((noreturn))
void kernel_main(uint32_t magic, uint32_t multiboot_info)
{
	const multiboot1_info_t *mb_info =
		(const multiboot1_info_t *)(uintptr_t)multiboot_info;
	cnu_fb_status_t fb_status;

	cnu_console_clear();
	cnu_clock_init();

	cnu_log("CNU kernel - x86_64\n");

	if (magic != MULTIBOOT1_BOOTLOADER_MAGIC) {
		cnu_log("ERROR: invalid Multiboot 1 magic: 0x");
		console_hex(magic);
		cnu_log("\n");
	} else {
		cnu_log("GRUB Multiboot 1 handoff: OK\n");
		cnu_log("Multiboot info address: 0x");
		console_hex(multiboot_info);
		cnu_log("\n");
	}

	fb_status = cnu_fb_init(mb_info);
	if (fb_status == CNU_FB_OK) {
		cnu_log("CNU framebuffer: initialized\n");
		cnu_log("Framebuffer dimensions: ");
		console_hex(cnu_fb_width());
		cnu_log(" x ");
		console_hex(cnu_fb_height());
		cnu_log("\n");
	} else {
		cnu_log("CNU framebuffer: unavailable or unsupported\n");
	}

	do_core_initcalls();
	cnu_log("CNU: core initialization complete\n");

	for (;;)
		__asm__ volatile ("cli; hlt");
}
