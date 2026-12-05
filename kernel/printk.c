/* SPDX-License-Identifier: GPL-2.0-only */

#include <cnu/printk.h>

#include <stddef.h>
#include <stdint.h>

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_MEMORY ((volatile uint16_t *)0xB8000)
#define VGA_COLOR  0x0F

#define PIT_INPUT_HZ 1193182u
#define PIT_CALIBRATION_COUNT 11932u

static size_t cursor;
static uint64_t tsc_frequency;
static uint64_t log_start_tsc;

static inline void outb(uint16_t port, uint8_t value)
{
	__asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
	uint8_t value;

	__asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
	return value;
}

static inline uint64_t read_tsc(void)
{
	uint32_t low;
	uint32_t high;

	__asm__ volatile ("rdtsc" : "=a"(low), "=d"(high));
	return ((uint64_t)high << 32) | low;
}

void cnu_console_clear(void)
{
	size_t i;

	for (i = 0; i < VGA_WIDTH * VGA_HEIGHT; ++i)
		VGA_MEMORY[i] = ((uint16_t)VGA_COLOR << 8) | ' ';

	cursor = 0;
}

static void console_putc(char c)
{
	if (c == '\n') {
		cursor = ((cursor / VGA_WIDTH) + 1) * VGA_WIDTH;
		return;
	}

	if (c == '\r') {
		cursor -= cursor % VGA_WIDTH;
		return;
	}

	if (cursor >= VGA_WIDTH * VGA_HEIGHT)
		cursor = 0;

	VGA_MEMORY[cursor++] = ((uint16_t)VGA_COLOR << 8) | (uint8_t)c;
}

static void console_write(const char *text)
{
	while (*text != '\0')
		console_putc(*text++);
}

static void console_u32_width(uint32_t value, unsigned int width)
{
	char digits[10];
	unsigned int count = 0;

	do {
		digits[count++] = (char)('0' + value % 10);
		value /= 10;
	} while (value != 0 && count < sizeof(digits));

	while (count < width) {
		console_putc('0');
		--width;
	}

	while (count != 0)
		console_putc(digits[--count]);
}

void cnu_clock_init(void)
{
	uint8_t port61;
	uint64_t start;
	uint64_t end;
	uint64_t elapsed;
	uint32_t timeout = 100000000u;

	/*
	 * Calibrate TSC against PIT channel 2 for approximately 10 ms.
	 * Channel 2 is used only during this short startup measurement.
	 */
	port61 = inb(0x61);
	outb(0x61, (uint8_t)((port61 & ~0x02u) | 0x01u));
	outb(0x43, 0xB0);
	outb(0x42, (uint8_t)(PIT_CALIBRATION_COUNT & 0xFF));
	outb(0x42, (uint8_t)(PIT_CALIBRATION_COUNT >> 8));

	start = read_tsc();

	while ((inb(0x61) & 0x20u) == 0 && timeout != 0)
		--timeout;

	end = read_tsc();
	outb(0x61, port61);

	if (timeout == 0 || end <= start) {
		tsc_frequency = 0;
		return;
	}

	elapsed = end - start;
	tsc_frequency = (elapsed * PIT_INPUT_HZ) / PIT_CALIBRATION_COUNT;
	log_start_tsc = end;
}

static void console_timestamp(void)
{
	uint64_t elapsed;
	uint64_t seconds;
	uint64_t fraction;

	console_putc('[');

	if (tsc_frequency == 0) {
		console_write("0000.00000");
	} else {
		elapsed = read_tsc() - log_start_tsc;
		seconds = elapsed / tsc_frequency;
		fraction = ((elapsed % tsc_frequency) * 100000u) /
			   tsc_frequency;

		console_u32_width((uint32_t)(seconds % 10000u), 4);
		console_putc('.');
		console_u32_width((uint32_t)fraction, 5);
	}

	console_write("] ");
}

void cnu_log(const char *message)
{
	console_timestamp();
	console_write(message);
}
