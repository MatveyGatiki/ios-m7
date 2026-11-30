/* copyfile.h — compatibility header for XNU host tools on Linux.
 *
 * macOS API. SETUP/installfile uses exactly one entry point:
 *   copyfile(from, to, NULL, COPYFILE_DATA)
 * so a plain read/write copy with the destination mode preserved is enough.
 */
#ifndef _XNU_LINUX_COMPAT_COPYFILE_H
#define _XNU_LINUX_COMPAT_COPYFILE_H

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>

typedef struct copyfile_state *copyfile_state_t;

#define COPYFILE_ACL      (1 << 0)
#define COPYFILE_STAT     (1 << 1)
#define COPYFILE_XATTR    (1 << 2)
#define COPYFILE_DATA     (1 << 3)
#define COPYFILE_SECURITY (COPYFILE_STAT | COPYFILE_ACL)
#define COPYFILE_METADATA (COPYFILE_SECURITY | COPYFILE_XATTR)
#define COPYFILE_ALL      (COPYFILE_METADATA | COPYFILE_DATA)

static inline int
copyfile(const char *from, const char *to, copyfile_state_t state, int flags)
{
	char buf[65536];
	struct stat st;
	int in, out;
	ssize_t n;

	(void)state;
	(void)flags;

	in = open(from, O_RDONLY);
	if (in < 0) {
		return -1;
	}
	if (fstat(in, &st) != 0) {
		close(in);
		return -1;
	}
	out = open(to, O_WRONLY | O_CREAT | O_TRUNC, st.st_mode & 07777);
	if (out < 0) {
		close(in);
		return -1;
	}
	while ((n = read(in, buf, sizeof(buf))) > 0) {
		ssize_t off = 0;
		while (off < n) {
			ssize_t w = write(out, buf + off, (size_t)(n - off));
			if (w <= 0) {
				close(in);
				close(out);
				return -1;
			}
			off += w;
		}
	}
	close(in);
	close(out);
	return (n < 0) ? -1 : 0;
}

static inline copyfile_state_t copyfile_state_alloc(void) { return (copyfile_state_t)0; }
static inline int copyfile_state_free(copyfile_state_t s) { (void)s; return 0; }

#endif /* _XNU_LINUX_COMPAT_COPYFILE_H */
