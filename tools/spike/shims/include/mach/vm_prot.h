/* mach/vm_prot.h — compatibility header for XNU host tools on Linux. */
#ifndef _XNU_LINUX_COMPAT_MACH_VM_PROT_H
#define _XNU_LINUX_COMPAT_MACH_VM_PROT_H

/* loader.h uses vm_prot_t for segment_command.maxprot/initprot. */
typedef int vm_prot_t;

#define VM_PROT_NONE     0x00
#define VM_PROT_READ     0x01
#define VM_PROT_WRITE    0x02
#define VM_PROT_EXECUTE  0x04
#define VM_PROT_DEFAULT  (VM_PROT_READ | VM_PROT_WRITE)
#define VM_PROT_ALL      (VM_PROT_READ | VM_PROT_WRITE | VM_PROT_EXECUTE)
#define VM_PROT_NO_CHANGE 0x08
#define VM_PROT_COPY     0x10

#endif /* _XNU_LINUX_COMPAT_MACH_VM_PROT_H */
