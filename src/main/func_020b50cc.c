#include "types.h"

extern u32 func_020b4e18(void *r, s32 id);

static inline BOOL isz(void *r)
{
    return func_020b4e18(r, 6) == 0;
}

BOOL func_020b50cc(void *r)
{
    if (isz(r)) {
        return 0;
    }
    return func_020b4e18(r, 6) == 0x34;
}
