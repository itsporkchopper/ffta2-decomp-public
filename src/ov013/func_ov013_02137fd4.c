#include "types.h"

extern u32 func_ov013_02138028(void *a, u32 v, u32 base, u32 n);

u32 func_ov013_02137fd4(void *a, u16 *p, u32 n)
{
    u32 v0 = p[0];
    u32 v1 = p[1];

    if (a == 0) {
        return 0;
    }
    if (p == 0) {
        return 0;
    }
    if (!(v0 & (1 << n))) {
        return 0;
    }
    if (!(v1 & (1 << n))) {
        return 0;
    }
    return func_ov013_02138028(a, v0, (u32)p + 4, n);
}
