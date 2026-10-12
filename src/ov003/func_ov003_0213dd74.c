#include "types.h"
extern u8 *data_ov003_0213f0a0;
static inline void clampx(u8 *s, s32 *pd, s32 *pa, s32 lo, s32 hi)
{
    s32 a = *pa;
    s32 d = a - *pd;
    if (d < lo) {
        *pd = a - lo;
        return;
    }
    if (d > hi) {
        *pd = a - hi;
    }
}
void func_ov003_0213dd74(void)
{
    u8 *s = data_ov003_0213f0a0;
    clampx(s, (s32 *)(s + 0xec), (s32 *)(*(u8 **)(s + 0x1bc) + 4), 0x40000, 0xc0000);
}
