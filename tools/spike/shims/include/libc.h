/* libc.h — compatibility header for building XNU's host tools on Linux.
 *
 * Apple's SETUP/ tools (config, kextsymboltool, mkheaders) include <libc.h>,
 * which exists in Apple's Libc as an umbrella over the POSIX headers plus a few
 * declarations. Linux has no such header, so clang stops with
 *   SETUP/kextsymboltool/kextsymboltool.c:23:10: fatal error: 'libc.h' file not found
 *
 * Put this on the include path with CPATH=.../shims/include; do not patch XNU.
 */
#ifndef _XNU_LINUX_COMPAT_LIBC_H
#define _XNU_LINUX_COMPAT_LIBC_H

#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <limits.h>

/* Apple's libc.h is an umbrella over the POSIX headers above. BSD-only entry
 * points (getprogname, setmode/getmode, fcopyfile) live in bsd_compat.h, which
 * is force-included into every host tool. */

#endif /* _XNU_LINUX_COMPAT_LIBC_H */
