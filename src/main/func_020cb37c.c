#include "types.h"

extern u8 *func_020caed0(u32 id);

u32 *func_020cb37c(s32 idx)
{
    u8 *t = func_020caed0(15);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 0x1ff) {
        idx = 0x1ff;
    }
    return (u32 *)t + idx;
}
