/* libkern/OSByteOrder.h — compatibility header for XNU host tools on Linux.
 *
 * xnu's tree has a libkern/ directory but not this header: it comes from the
 * macOS SDK (Libkern.framework). architecture/byte_order.h includes it for the
 * OSSwap* family, so the byte-swap macros are provided here for a little-endian
 * host (x86_64 Linux).
 */
#ifndef _XNU_LINUX_COMPAT_OSBYTEORDER_H
#define _XNU_LINUX_COMPAT_OSBYTEORDER_H

#include <stdint.h>

#define OSSwapInt16(x) ((uint16_t)__builtin_bswap16((uint16_t)(x)))
#define OSSwapInt32(x) ((uint32_t)__builtin_bswap32((uint32_t)(x)))
#define OSSwapInt64(x) ((uint64_t)__builtin_bswap64((uint64_t)(x)))

/* Host is little-endian. */
#define OSSwapHostToLittleInt16(x) ((uint16_t)(x))
#define OSSwapHostToLittleInt32(x) ((uint32_t)(x))
#define OSSwapHostToLittleInt64(x) ((uint64_t)(x))
#define OSSwapLittleToHostInt16(x) ((uint16_t)(x))
#define OSSwapLittleToHostInt32(x) ((uint32_t)(x))
#define OSSwapLittleToHostInt64(x) ((uint64_t)(x))

#define OSSwapHostToBigInt16(x) OSSwapInt16(x)
#define OSSwapHostToBigInt32(x) OSSwapInt32(x)
#define OSSwapHostToBigInt64(x) OSSwapInt64(x)
#define OSSwapBigToHostInt16(x) OSSwapInt16(x)
#define OSSwapBigToHostInt32(x) OSSwapInt32(x)
#define OSSwapBigToHostInt64(x) OSSwapInt64(x)

#define OSSwapBigToLittle16(x) OSSwapInt16(x)
#define OSSwapBigToLittle32(x) OSSwapInt32(x)
#define OSSwapBigToLittle64(x) OSSwapInt64(x)
#define OSSwapLittleToBig16(x) OSSwapInt16(x)
#define OSSwapLittleToBig32(x) OSSwapInt32(x)
#define OSSwapLittleToBig64(x) OSSwapInt64(x)

static inline uint16_t OSSwapHostToBigConstInt16(uint16_t x) { return OSSwapInt16(x); }
static inline uint32_t OSSwapHostToBigConstInt32(uint32_t x) { return OSSwapInt32(x); }
static inline uint64_t OSSwapHostToBigConstInt64(uint64_t x) { return OSSwapInt64(x); }

#endif /* _XNU_LINUX_COMPAT_OSBYTEORDER_H */
