#include "types.h"

extern u32 func_020b4e18(void *r, s32 id);

static inline BOOL isz(void *r)
{
    return func_020b4e18(r, 6) == 0;
}

extern s32 func_020b6140(void *r, s32 id);

static inline BOOL nz(void *r)
{
    return func_020b4e18(r, 4) != 0;
}

BOOL func_020b51d4(void *r)
{
    if (isz(r)) {
        return 0;
    }
    if (func_020b6140(r, 0x7f) == 1) {
        return 1;
    }
    if (nz(r) && func_020b6140(r, 0x59) != 0) {
        return 1;
    }
    return 0;
}
