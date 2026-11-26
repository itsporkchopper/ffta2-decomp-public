#include "types.h"

extern u32 WmGetSharedDataAddress(void *a, u32 v, u32 base, u32 n);

#pragma opt_propagation off
u32 WM_GetSharedDataAddress(void *a, u16 *p, u32 n)
{
    u32 v0 = p[0];
    u32 v1 = p[1];
    u32 one = 1;

    if (a == 0) {
        return 0;
    }
    if (p == 0) {
        return 0;
    }
    if (!(v0 & (one << n))) {
        return 0;
    }
    if (!(v1 & (one << n))) {
        return 0;
    }
    return WmGetSharedDataAddress(a, v0, (u32)p + 4, n);
}
#pragma opt_propagation reset
