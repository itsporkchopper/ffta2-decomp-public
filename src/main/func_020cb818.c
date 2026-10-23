#include "types.h"

extern u8 *func_020caed0(u32 id);

u8 *func_020cb818(s32 idx)
{
    u8 *t = func_020caed0(34);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 7) {
        idx = 7;
    }
    return t + (idx) * 32;
}
