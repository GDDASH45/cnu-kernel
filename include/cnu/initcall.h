/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef CNU_KERNEL_INITCALL_H
#define CNU_KERNEL_INITCALL_H

typedef int (*cnu_initcall_t)(void);

/*
 * Register a function for the core initialization stage.
 * The linker keeps these pointers in registration order.
 */
#define __CNU_INITCALL_JOIN_INNER(a, b) a##b
#define __CNU_INITCALL_JOIN(a, b) __CNU_INITCALL_JOIN_INNER(a, b)
#define core_initcall(fn) \
	static cnu_initcall_t __CNU_INITCALL_JOIN(__cnu_core_initcall_, __COUNTER__) \
	__attribute__((used, section("cnu_core_initcalls"))) = (fn)

void do_core_initcalls(void);

#endif
