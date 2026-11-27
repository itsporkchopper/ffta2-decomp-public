#include "types.h"

extern u32 Unit_GetProperty(void *r, s32 id);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

BOOL Unit_IsType34(void *r)
{
    if (isz(r)) {
        return 0;
    }
    return Unit_GetProperty(r, 6) == 0x34;
}
