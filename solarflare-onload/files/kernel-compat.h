/* SPDX-License-Identifier: GPL-2.0 */
/* Compatibility definitions for building Onload against Linux 7.3+. */
#ifndef ONLOAD_TALOS_KERNEL_COMPAT_H
#define ONLOAD_TALOS_KERNEL_COMPAT_H

#include <linux/types.h>

/* strncpy() is no longer provided by the kernel. */
static inline char *onload_compat_strncpy(char *dest, const char *src, size_t count)
{
	char *tmp = dest;

	while (count) {
		if ((*tmp = *src) != 0)
			src++;
		tmp++;
		count--;
	}

	return dest;
}

#define strncpy(d, s, n) onload_compat_strncpy((d), (s), (n))

/* rdmsrl() is now named rdmsrq(). */
#ifndef rdmsrl
#define rdmsrl(msr, val) rdmsrq((msr), (val))
#endif

#endif
