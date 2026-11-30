/* mach/mach_init.h — compatibility header for XNU host tools on Linux.
 *
 * SETUP/kextsymboltool includes <mach/mach_init.h> but uses almost nothing from
 * Mach: mach_init(), mach_vm_round_page(), and the vm_size_t/vm_offset_t types.
 * Linux has no Mach, so provide those five things and nothing else.
 */
#ifndef _XNU_LINUX_COMPAT_MACH_INIT_H
#define _XNU_LINUX_COMPAT_MACH_INIT_H

#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <mach/boolean.h>

typedef uintptr_t vm_offset_t;
typedef uintptr_t vm_size_t;
typedef unsigned int mach_port_t;
typedef int kern_return_t;

#ifndef KERN_SUCCESS
#define KERN_SUCCESS 0
#endif

static inline vm_size_t mach_vm_round_page(vm_size_t x)
{
	long pg = sysconf(_SC_PAGESIZE);
	if (pg <= 0) {
		pg = 4096;
	}
	return (vm_size_t)(((x + (vm_size_t)pg - 1) / (vm_size_t)pg) * (vm_size_t)pg);
}

static inline void mach_init(void) { }

#endif /* _XNU_LINUX_COMPAT_MACH_INIT_H */
