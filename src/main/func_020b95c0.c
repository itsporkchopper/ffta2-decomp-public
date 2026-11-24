#include "types.h"

typedef struct {
    u8 p0[0xc];
    u16 fc;
} U;

extern u32 Unit_GetProperty(U *u, u32 n);

static inline BOOL z6(U *u)
{
    return Unit_GetProperty(u, 6) == 0;
}

static inline BOOL nz4(U *u)
{
    return Unit_GetProperty(u, 4) != 0;
}

static inline BOOL tm(U *u, u32 m)
{
    return (Unit_GetProperty(u, 8) & m) != 0;
}

s32 func_020b95c0(U *a, U *b)
{
    u32 v;
    u32 r7;

    v = a->fc;
    if (z6(b)) goto fail;
    if (tm(b, 0x40)) goto fail;
    r7 = 0;
    if (tm(b, 0x20)) {
        if (tm(b, 0x1000)) r7 = 1;
    }
    if (r7) {
    fail:
        return -1;
    }
    if (b == a) return -1;
    if (nz4(b)) return -1;
    if (b->fc & 0x8000) return -1;
    return v == Unit_GetProperty(b, 9);
}
