/* mach-o/arch.h — compatibility header for XNU host tools on Linux.
 *
 * macOS SDK header. Darwin's NXArchInfo has FIVE fields (the last is a
 * description string, not two integer masks); kextsymboltool's own table is
 * initialised with five values, which is how this layout was confirmed.
 */
#ifndef _XNU_LINUX_COMPAT_MACH_O_ARCH_H
#define _XNU_LINUX_COMPAT_MACH_O_ARCH_H

#include <stdint.h>
#include <stddef.h>
#include <mach/machine.h>
#include <architecture/byte_order.h>

struct NXArchInfo {
	const char *name;
	cpu_type_t cputype;
	cpu_subtype_t cpusubtype;
	enum NXByteOrder byteorder;
	const char *description;
};
typedef struct NXArchInfo NXArchInfo;

static const NXArchInfo _xnu_compat_archs[] = {
	{ "x86_64", CPU_TYPE_X86_64, CPU_SUBTYPE_X86_64_ALL, NX_LittleEndian, NULL },
	{ "armv7", CPU_TYPE_ARM, CPU_SUBTYPE_ARM_V7, NX_LittleEndian, NULL },
	{ "armv7s", CPU_TYPE_ARM, CPU_SUBTYPE_ARM_V7S, NX_LittleEndian, NULL },
	{ "armv7k", CPU_TYPE_ARM, CPU_SUBTYPE_ARM_V7K, NX_LittleEndian, NULL },
	{ "arm64", CPU_TYPE_ARM64, CPU_SUBTYPE_ARM64_ALL, NX_LittleEndian, NULL },
};

static inline const NXArchInfo *
NXGetLocalArchInfo(void)
{
	/* Host is x86_64 Linux; target architecture comes from the command line. */
	return &_xnu_compat_archs[0];
}

static inline const NXArchInfo *
NXGetArchInfoFromCpuType(cpu_type_t cputype, cpu_subtype_t cpusubtype)
{
	size_t i;
	for (i = 0; i < sizeof(_xnu_compat_archs) / sizeof(_xnu_compat_archs[0]); i++) {
		if (_xnu_compat_archs[i].cputype == cputype &&
		    _xnu_compat_archs[i].cpusubtype == cpusubtype) {
			return &_xnu_compat_archs[i];
		}
	}
	return NULL;
}

static inline void
NXFreeArchInfo(const NXArchInfo *arch)
{
	(void)arch;
}

#endif /* _XNU_LINUX_COMPAT_MACH_O_ARCH_H */
