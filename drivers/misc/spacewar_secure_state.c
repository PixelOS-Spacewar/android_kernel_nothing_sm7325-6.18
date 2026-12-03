// SPDX-License-Identifier: GPL-2.0-only
#include <linux/init.h>
#include <linux/kstrtox.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

static bool secure_state __ro_after_init;

static int __init spacewar_secure_fuse_setup(char *value)
{
	return value ? kstrtobool(value, &secure_state) : -EINVAL;
}
early_param("is_secure_fuse", spacewar_secure_fuse_setup);

static int spacewar_secure_state_show(struct seq_file *m, void *data)
{
	seq_printf(m, "%u\n", secure_state);
	return 0;
}

static int __init spacewar_secure_state_init(void)
{
	if (!proc_create_single("secure_state", 0444, NULL, spacewar_secure_state_show))
		return -ENOMEM;
	return 0;
}
device_initcall(spacewar_secure_state_init);
