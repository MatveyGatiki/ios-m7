/* mach/machine/thread_status.h — compatibility header for XNU host tools on Linux.
 *
 * loader.h (in-tree) needs the ARM thread-state structs to interpret LC_UNIXTHREAD
 * commands in the Mach-O files kextsymboltool reads. Only the layouts matter here.
 */
#ifndef _XNU_LINUX_COMPAT_MACH_THREAD_STATUS_H
#define _XNU_LINUX_COMPAT_MACH_THREAD_STATUS_H

#include <stdint.h>

typedef uint32_t natural_t;
typedef natural_t *thread_state_t;
typedef unsigned int thread_state_flavor_t;

#define ARM_THREAD_STATE      1
#define ARM_THREAD_STATE32    1
#define ARM_THREAD_STATE64    6
#define ARM_THREAD_STATE_COUNT 17
#define ARM_THREAD_STATE64_COUNT 68

struct arm_thread_state32_t {
	uint32_t __r[13];
	uint32_t __sp;
	uint32_t __lr;
	uint32_t __pc;
	uint32_t __cpsr;
};
typedef struct arm_thread_state32_t arm_thread_state32_t;
typedef struct arm_thread_state32_t arm_thread_state_t;

struct arm_thread_state64_t {
	uint64_t __x[29];
	uint64_t __fp;
	uint64_t __lr;
	uint64_t __sp;
	uint64_t __pc;
	uint32_t __cpsr;
	uint32_t __pad;
};
typedef struct arm_thread_state64_t arm_thread_state64_t;

#endif /* _XNU_LINUX_COMPAT_MACH_THREAD_STATUS_H */
