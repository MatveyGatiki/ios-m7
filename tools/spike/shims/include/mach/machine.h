/* mach/machine.h — compatibility header for XNU host tools on Linux. */
#ifndef _XNU_LINUX_COMPAT_MACH_MACHINE_H
#define _XNU_LINUX_COMPAT_MACH_MACHINE_H

#include <stdint.h>
#include <stddef.h>
#include <mach/boolean.h>

/* Mach address types, needed by SETUP tools via mach-o/loader.h. Host is 64-bit. */
typedef uintptr_t vm_offset_t;
typedef uintptr_t vm_size_t;
typedef unsigned int natural_t;

typedef int cpu_type_t;
typedef int cpu_subtype_t;
typedef int cpu_threadtype_t;

#define CPU_ARCH_ABI64 0x01000000

#define CPU_TYPE_ANY   (-1)
#define CPU_TYPE_X86   7
#define CPU_TYPE_X86_64 (CPU_TYPE_X86 | CPU_ARCH_ABI64)
#define CPU_TYPE_ARM   12
#define CPU_TYPE_ARM64 (CPU_TYPE_ARM | CPU_ARCH_ABI64)

#define CPU_SUBTYPE_MASK   0xff000000
#define CPU_SUBTYPE_LIB64  0x80000000

#define CPU_SUBTYPE_X86_64_ALL 3
#define CPU_SUBTYPE_X86_64_H   8
#define CPU_SUBTYPE_ARM_ALL    0
#define CPU_SUBTYPE_ARM_V7     9
#define CPU_SUBTYPE_ARM_V7S    11
#define CPU_SUBTYPE_ARM_V7K    12
#define CPU_SUBTYPE_ARM64_ALL  0
#define CPU_SUBTYPE_ARM64_V8   1

#endif /* _XNU_LINUX_COMPAT_MACH_MACHINE_H */
