/* mach-o/arch.h — compatibility header for XNU host tools on Linux.
 *
 * Not part of xnu's EXTERNAL_HEADERS; it belongs to the macOS SDK. kextsymboltool
 * only needs the NXArchInfo struct, NX_LittleEndian, NXGetLocalArchInfo() and a
 * CPU-type lookup, so those are supplied here.
 */
#ifndef _XNU_LINUX_COMPAT_MACH_O_ARCH_H
#define _XNU_LINUX_COMPAT_MACH_O_ARCH_H

#include <stdint.h>
#include <stddef.h>

typedef int cpu_type_t;
typedef int cpu_subtype_t;

enum {
	NX_UnknownByteOrder = 0,
	NX_LittleEndian = 1,
	NX_BigEndian = 2
};

struct NXArchInfo {
	const char *name;
	cpu_type_t cputype;
	cpu_subtype_t cpusubtype;
	uint32_t byteorder;
	uint32_t cpusubtype_mask;
	uint32_t capability;
};
typedef struct NXArchInfo NXArchInfo;

#ifndef CPU_TYPE_ARM
#define CPU_TYPE_ARM 12
#endif
#ifndef CPU_TYPE_ARM64
#define CPU_TYPE_ARM64 0x0100000c
#endif
#ifndef CPU_TYPE_X86_64
#define CPU_TYPE_X86_64 0x01000007
#endif

static const NXArchInfo _xnu_compat_archs[] = {
	{ "x86_64", CPU_TYPE_X86_64, 3, NX_LittleEndian, 0, 0 },
	{ "armv7", CPU_TYPE_ARM, 9, NX_LittleEndian, 0, 0 },
	{ "armv7s", CPU_TYPE_ARM, 11, NX_LittleEndian, 0, 0 },
	{ "armv7k", CPU_TYPE_ARM, 12, NX_LittleEndian, 0, 0 },
	{ "arm64", CPU_TYPE_ARM64, 0, NX_LittleEndian, 0, 0 },
};

static inline const NXArchInfo *
NXGetLocalArchInfo(void)
{
	/* The host here is x86_64 Linux; only kextsymboltool's own bookkeeping
	 * looks at this. Target arch comes from the command line. */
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
