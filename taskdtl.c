// SPDX-License-Identifier: GPL-2.0-only
/* taskdtl module : prints as many details as possible regarding the giventask.
 * Copyright (c) 2026 D'Orus Tsitera. All Rights Reserved.
 *
 *Tested with kernel v6.18.37
 *
 */
#include "asm-generic/errno-base.h"
// #define pr_fmt(fmt) "%s:%s(): " fmt, KBUILD_MODNAME, __func__

#include "linux/moduleparam.h"
#include "linux/printk.h"
#include "linux/sched/task.h"
#include "linux/uidgid.h"
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/sched.h>

#include <linux/sched/signal.h>

// Custom lib
#include "convenient.h"
#include "klib.h"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("D'Orus Tsitera");
MODULE_DESCRIPTION("Module to print detail regarding to giventask");
MODULE_VERSION("0.1");

/* Prototype */
static int show_thread_data(void);

/* Module parameter mp_pid */
static int mp_pid;
module_param(mp_pid, int, 0660);
MODULE_PARM_DESC(mp_pid, " pid of your thread ");

static int show_thread_data(void)
{
	struct task_struct *p, *t = NULL;

	for_each_process_thread(p, t) {
		get_task_struct(t);
		task_lock(t);

		if (p->tgid == mp_pid) {
			pr_info("<-------------------------%s-------------------------->\n",
				p->comm);

			/* clang-format off */
			pr_info("Task struct @ 0x%px ::\n"
				      "Process/thread: %16s, TGID %6d, PID  %6d\n"
				      "                         RealUID:  %6u, EffUID: %6u\n",
				p, t->comm, p->tgid, t->pid,
				__kuid_val(t->cred->uid),
				__kuid_val(t->cred->euid));
			/* clang-format on */
		}

		task_unlock(t);
		put_task_struct(t);
	}
	return 0;
}

static int __init taskdtl_init(void)
{
	int ret;

	pr_info("taskdtl module init !\n");

	ret = show_thread_data();

	return 0;
}

static void __exit taskdtl_exit(void)
{
	pr_info("taskdtl exit !\n");
}

module_init(taskdtl_init);
module_exit(taskdtl_exit);
