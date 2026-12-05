/* SPDX-License-Identifier: GPL-2.0-only */

#include <cnu/initcall.h>
#include <cnu/printk.h>

extern cnu_initcall_t __cnu_core_initcall_start[];
extern cnu_initcall_t __cnu_core_initcall_end[];

void do_core_initcalls(void)
{
	cnu_initcall_t *call;

	cnu_log("CNU: running core initcalls\n");

	for (call = __cnu_core_initcall_start;
	     call < __cnu_core_initcall_end; ++call) {
		int status = (*call)();

		if (status == 0)
			cnu_log("CNU: core initcall completed\n");
		else
			cnu_log("CNU: core initcall failed\n");
	}
}
