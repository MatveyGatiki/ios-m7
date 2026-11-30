/* mach-o/swap.h — compatibility header for XNU host tools on Linux.
 *
 * macOS SDK header (not in the xnu tree). kextsymboltool calls eight of the
 * swap_* helpers to byte-swap Mach-O structures read from disk. They are
 * implemented here from the struct layouts in the tree's own loader.h/nlist.h;
 * no Apple source is copied.
 */
#ifndef _XNU_LINUX_COMPAT_MACH_O_SWAP_H
#define _XNU_LINUX_COMPAT_MACH_O_SWAP_H

#include <stdint.h>
#include <mach-o/loader.h>
#include <mach-o/nlist.h>
#include <libkern/OSByteOrder.h>

static inline void swap_mach_header(struct mach_header *mh)
{
	mh->magic = OSSwapInt32(mh->magic);
	mh->cputype = OSSwapInt32(mh->cputype);
	mh->cpusubtype = OSSwapInt32(mh->cpusubtype);
	mh->filetype = OSSwapInt32(mh->filetype);
	mh->ncmds = OSSwapInt32(mh->ncmds);
	mh->sizeofcmds = OSSwapInt32(mh->sizeofcmds);
	mh->flags = OSSwapInt32(mh->flags);
}

static inline void swap_mach_header_64(struct mach_header_64 *mh)
{
	swap_mach_header((struct mach_header *)mh);
	mh->reserved = OSSwapInt32(mh->reserved);
}

static inline void swap_segment_command(struct segment_command *sc)
{
	/* segname is a byte string, not a swapped field */
	sc->cmd = OSSwapInt32(sc->cmd);
	sc->cmdsize = OSSwapInt32(sc->cmdsize);
	sc->vmaddr = OSSwapInt32(sc->vmaddr);
	sc->vmsize = OSSwapInt32(sc->vmsize);
	sc->fileoff = OSSwapInt32(sc->fileoff);
	sc->filesize = OSSwapInt32(sc->filesize);
	sc->maxprot = OSSwapInt32(sc->maxprot);
	sc->initprot = OSSwapInt32(sc->initprot);
	sc->nsects = OSSwapInt32(sc->nsects);
	sc->flags = OSSwapInt32(sc->flags);
}

static inline void swap_segment_command_64(struct segment_command_64 *sc)
{
	sc->cmd = OSSwapInt32(sc->cmd);
	sc->cmdsize = OSSwapInt32(sc->cmdsize);
	sc->vmaddr = OSSwapInt64(sc->vmaddr);
	sc->vmsize = OSSwapInt64(sc->vmsize);
	sc->fileoff = OSSwapInt64(sc->fileoff);
	sc->filesize = OSSwapInt64(sc->filesize);
	sc->maxprot = OSSwapInt32(sc->maxprot);
	sc->initprot = OSSwapInt32(sc->initprot);
	sc->nsects = OSSwapInt32(sc->nsects);
	sc->flags = OSSwapInt32(sc->flags);
}

static inline void swap_symtab_command(struct symtab_command *st)
{
	st->cmd = OSSwapInt32(st->cmd);
	st->cmdsize = OSSwapInt32(st->cmdsize);
	st->symoff = OSSwapInt32(st->symoff);
	st->nsyms = OSSwapInt32(st->nsyms);
	st->stroff = OSSwapInt32(st->stroff);
	st->strsize = OSSwapInt32(st->strsize);
}

static inline void swap_uuid_command(struct uuid_command *uc)
{
	uc->cmd = OSSwapInt32(uc->cmd);
	uc->cmdsize = OSSwapInt32(uc->cmdsize);
	/* uuid bytes are endian-neutral */
}

static inline void swap_nlist(struct nlist *nl)
{
	nl->n_un.n_strx = OSSwapInt32(nl->n_un.n_strx);
	nl->n_desc = OSSwapInt16(nl->n_desc);
	nl->n_value = OSSwapInt32(nl->n_value);
}

static inline void swap_nlist_64(struct nlist_64 *nl)
{
	nl->n_un.n_strx = OSSwapInt32(nl->n_un.n_strx);
	nl->n_desc = OSSwapInt16(nl->n_desc);
	nl->n_value = OSSwapInt64(nl->n_value);
}

#endif /* _XNU_LINUX_COMPAT_MACH_O_SWAP_H */
