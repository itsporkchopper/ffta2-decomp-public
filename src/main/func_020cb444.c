#include "types.h"

extern u8 *func_020caed0(u32 id);

u8 *func_020cb444(s32 idx)
{
    u8 *t = func_020caed0(18);
    if (t == 0) {
        return 0;
    }
    if (idx < 431) {
        idx = 431;
    } else if (idx > 634) {
        idx = 634;
    }
    return t + (idx - 431) * 8;
}
