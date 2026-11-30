/* uuid/uuid.h — compatibility header for XNU host tools on Linux.
 *
 * kextsymboltool calls uuid_generate() once (to stamp the kext symbol section).
 * macOS gets it from libuuid via libSystem; rather than add -luuid to the link,
 * a v4 generator is provided inline from /dev/urandom.
 */
#ifndef _XNU_LINUX_COMPAT_UUID_H
#define _XNU_LINUX_COMPAT_UUID_H

#include <stdio.h>
#include <string.h>
#include <stdint.h>

typedef unsigned char uuid_t[16];

static inline void
uuid_generate(uuid_t out)
{
	FILE *f = fopen("/dev/urandom", "rb");
	if (f != NULL) {
		size_t got = fread(out, 1, 16, f);
		fclose(f);
		if (got == 16) {
			out[6] = (unsigned char)((out[6] & 0x0f) | 0x40); /* version 4 */
			out[8] = (unsigned char)((out[8] & 0x3f) | 0x80); /* variant */
			return;
		}
	}
	memset(out, 0, 16);
}

#endif /* _XNU_LINUX_COMPAT_UUID_H */
