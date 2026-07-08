// SPDX-License_Identifier: GPL-0.2-only
/* taskdtl module : prints as many details as possible regarding the giventask.
 * Copyright (c) 2026 D'Orus Tsitera. All Rights Reserved.
 *
 *Tested with kernel v6.18.37
 *
 * */
#define pr_fmt(fmt) "%s:%s(): " fmt, KBUILD_MODNAME, __func__

#include "linux/moduleparam.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/sched.h>
#include <linux/delay.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("D'Orus Tsitera");
MODULE_DESCRIPTION("Module to print detail regarding to giventask");

/* Module parameter mp_pid */
static int mp_pid;
module_param(mp_pid, int, 0660);
MODULE_PARM_DESC(mp_pid, " pid of your thread ");

static int __init taskdtl_init(void)
{
	pr_info("taskdtl module init !\n");
	return 0;
}

static void __exit taskdtl_exit(void)
{
	pr_info("taskdtl exit !\n");
}

module_init(taskdtl_init);
module_exit(taskdtl_exit);
