/* bsd_compat.h — force-included into XNU's host tools on Linux.
 *
 * Some SETUP tools use BSD libc entry points that glibc simply does not declare
 * (getprogname, setmode/getmode, fcopyfile) plus Darwin-only constants
 * (O_SYMLINK). Shadowing <stdlib.h>/<fcntl.h> would be reckless, so this header
 * is added with -include and defines them inline.
 */
#ifndef _XNU_LINUX_BSD_COMPAT_H
#define _XNU_LINUX_BSD_COMPAT_H

#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>

/* --- getprogname() --- */
extern const char *__progname;
static inline const char *getprogname(void)
{
	return __progname;
}

/* --- setmode()/getmode(): the "set" is just the parsed mode bits --- */
static inline void *setmode(const char *mode_str)
{
	mode_t m = 0;
	const char *p = mode_str;
	if (p == NULL) {
		return (void *)(uintptr_t)0;
	}
	while (*p != '\0') {
		if (*p >= '0' && *p <= '7') {
			m = (mode_t)((m << 3) | (mode_t)(*p - '0'));
		} else {
			break;
		}
		p++;
	}
	return (void *)(uintptr_t)m;
}

static inline mode_t getmode(const void *set, mode_t base)
{
	mode_t m = (mode_t)(uintptr_t)set;
	return (m != 0) ? m : base;
}

/* --- Darwin's O_SYMLINK: open the link itself. Best effort on Linux. --- */
#ifndef O_SYMLINK
#define O_SYMLINK O_NOFOLLOW
#endif

/* --- fcopyfile(): copy between open descriptors --- */
static inline int fcopyfile(int from, int to, void *state, int flags)
{
	char buf[65536];
	ssize_t n;
	(void)state;
	(void)flags;
	while ((n = read(from, buf, sizeof(buf))) > 0) {
		ssize_t off = 0;
		while (off < n) {
			ssize_t w = write(to, buf + off, (size_t)(n - off));
			if (w <= 0) {
				return -1;
			}
			off += w;
		}
	}
	return (n < 0) ? -1 : 0;
}

#endif /* _XNU_LINUX_BSD_COMPAT_H */
