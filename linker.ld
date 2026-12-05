/* SPDX-License-Identifier: GPL-2.0-only */

OUTPUT_FORMAT(elf64-x86-64)
OUTPUT_ARCH(i386:x86-64)
ENTRY(_start)

SECTIONS
{
	. = 1M;

	.multiboot ALIGN(4) :
	{
		KEEP(*(.multiboot))
	}

	.text ALIGN(4K) :
	{
		*(.text.boot)
		*(.text .text.*)
	}

	.rodata ALIGN(4K) :
	{
		*(.rodata .rodata.*)
	}

	.data ALIGN(4K) :
	{
		*(.data .data.*)
	}

	.cnu_core_initcalls ALIGN(8) :
	{
		__cnu_core_initcall_start = .;
		KEEP(*(cnu_core_initcalls))
		__cnu_core_initcall_end = .;
	}

	.bss ALIGN(4K) (NOLOAD) :
	{
		*(COMMON)
		*(.bss .bss.*)
	}

	/DISCARD/ :
	{
		*(.eh_frame)
		*(.note)
		*(.comment)
	}
}
