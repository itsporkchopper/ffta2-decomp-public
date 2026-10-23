#include "types.h"

extern u8 *func_020caed0(u32 id);

u8 *func_020cb700(s32 idx)
{
    u8 *t = func_020caed0(29);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 9) {
        idx = 9;
    }
    return t + (idx) * 4;
}
