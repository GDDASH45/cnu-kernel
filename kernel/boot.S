/* SPDX-License-Identifier: GPL-2.0-only */

.section .multiboot,"a"
.align 4
.long 0x1BADB002
.long 0x00000007
.long -(0x1BADB002 + 0x00000007)
.long 0
.long 1024
.long 768
.long 32

.section .text.boot,"ax"
.code32
.global _start
.type _start, @function

_start:
	cli
	movl $stack_top, %esp

	/* Preserve the Multiboot 1 handoff values before changing modes. */
	movl %eax, multiboot_magic
	movl %ebx, multiboot_info

	/* Connect the PML4 to the page-directory-pointer table. */
	movl $pdpt_table, %eax
	orl $0x03, %eax
	movl %eax, p4_table
	movl $0, p4_table+4

	/* Map the first 4 GiB with 2 MiB identity-mapped pages. */
	xorl %ecx, %ecx
1:
	movl %ecx, %eax
	shll $21, %eax
	orl $0x83, %eax
	movl %eax, pd_tables(,%ecx,8)
	movl $0, pd_tables+4(,%ecx,8)
	incl %ecx
	cmpl $2048, %ecx
	jne 1b

	/* Point four PDPT entries at the four page directories. */
	xorl %ecx, %ecx
2:
	movl %ecx, %eax
	shll $12, %eax
	addl $pd_tables, %eax
	orl $0x03, %eax
	movl %eax, pdpt_table(,%ecx,8)
	movl $0, pdpt_table+4(,%ecx,8)
	incl %ecx
	cmpl $4, %ecx
	jne 2b

	/* Install 64-bit code and data descriptors. */
	lgdt gdt64_pointer

	/* Enable PAE and 2 MiB pages. */
	movl %cr4, %eax
	orl $0x30, %eax
	movl %eax, %cr4

	/* Load the PML4 address. */
	movl $p4_table, %eax
	movl %eax, %cr3

	/* Set EFER.LME to enable long mode. */
	movl $0xC0000080, %ecx
	rdmsr
	orl $0x00000100, %eax
	wrmsr

	/* Enable paging; the far jump activates 64-bit code mode. */
	movl %cr0, %eax
	orl $0x80000000, %eax
	movl %eax, %cr0
	ljmp $0x08, $long_mode_entry

.code64
long_mode_entry:
	movw $0x10, %ax
	movw %ax, %ds
	movw %ax, %es
	movw %ax, %ss
	xorw %ax, %ax
	movw %ax, %fs
	movw %ax, %gs

	movq $stack_top, %rsp
	xorq %rbp, %rbp

	/* SysV x86_64: kernel_main(magic, multiboot_info). */
	movl multiboot_magic(%rip), %edi
	movl multiboot_info(%rip), %esi
	call kernel_main

3:
	cli
	hlt
	jmp 3b

.size _start, . - _start

.section .rodata
.align 8
gdt64:
	.quad 0x0000000000000000
	.quad 0x00AF9A000000FFFF
	.quad 0x00CF92000000FFFF
gdt64_end:

gdt64_pointer:
	.word gdt64_end - gdt64 - 1
	.long gdt64

.section .bss
.align 4
multiboot_magic:
	.long 0
multiboot_info:
	.long 0

.align 4096
p4_table:
	.skip 4096
.align 4096
pdpt_table:
	.skip 4096
.align 4096
pd_tables:
	.skip 16384

.align 16
stack_bottom:
	.skip 16384
stack_top:

.section .note.GNU-stack,"",@progbits
