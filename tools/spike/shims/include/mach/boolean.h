/* mach/boolean.h — compatibility header for XNU host tools on Linux. */
#ifndef _XNU_LINUX_COMPAT_MACH_BOOLEAN_H
#define _XNU_LINUX_COMPAT_MACH_BOOLEAN_H

typedef unsigned int boolean_t;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

#endif /* _XNU_LINUX_COMPAT_MACH_BOOLEAN_H */
