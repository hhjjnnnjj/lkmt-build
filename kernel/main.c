// SPDX-License-Identifier: GPL-2.0-only
/*
 * lkmt - zero-phase minimal KernelSU LKM test.
 * 不做任何 patch、不碰 kobject、不注册 kprobe。
 * 只验证：模块能载入、参数 kallsyms_lookup_name_fn 能收到、能查符号、dmesg 有输出、能干净退出。
 */
#include "kernel.h"

#if !defined(__aarch64__)
static_assert(1 == 0, "ARM64 only!");
#endif

#ifdef pr_fmt
#undef pr_fmt
#define pr_fmt(fmt) "lkmt: " fmt
#endif

#ifdef MODULE /* overrides for LKM */

static uintptr_t kallsyms_lookup_name_fn = 0x0;
static __nocfi unsigned long __kallsyms_lookup_name(const char *name)
{
	assume(!!kallsyms_lookup_name_fn);
	return ((typeof (__kallsyms_lookup_name) *)kallsyms_lookup_name_fn)(name);
}
#define kallsyms_lookup_name __kallsyms_lookup_name

module_param(kallsyms_lookup_name_fn, ulong, 0000);
MODULE_PARM_DESC(kallsyms_lookup_name_fn, "kallsyms_lookup_name symaddr");

static struct kobject *mod_kobj_parent_backup = nullptr;

#endif /* MODULE */

#include "arch.h"

static int __init lkmt_init(void)
{
	pr_info("lkmt: Hello World!\n");
	pr_info("lkmt: kallsyms_lookup_name_fn = 0x%lx\n", (unsigned long)kallsyms_lookup_name_fn);

	if (kallsyms_lookup_name_fn) {
		unsigned long a;
		a = kallsyms_lookup_name("kallsyms_lookup_name");
		pr_info("lkmt: lookup(kallsyms_lookup_name) = 0x%lx\n", a);
		a = kallsyms_lookup_name("__arm64_sys_getppid");
		pr_info("lkmt: lookup(__arm64_sys_getppid) = 0x%lx\n", a);
		a = kallsyms_lookup_name("find_user");
		pr_info("lkmt: lookup(find_user) = 0x%lx\n", a);
	}
	return 0;
}

static void __exit lkmt_exit(void)
{
	pr_info("lkmt: exit Goodbye!\n");
}

module_init(lkmt_init);
module_exit(lkmt_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("xx");
MODULE_DESCRIPTION("lkmt: zero-phase minimal LKM test");

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 13, 0)
MODULE_IMPORT_NS("VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver");
#elif LINUX_VERSION_CODE >= KERNEL_VERSION(5, 0, 0)
MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver);
#endif
