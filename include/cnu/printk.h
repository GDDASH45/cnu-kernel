/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef CNU_KERNEL_PRINTK_H
#define CNU_KERNEL_PRINTK_H

void cnu_console_clear(void);
void cnu_clock_init(void);
void cnu_log(const char *message);

#endif
