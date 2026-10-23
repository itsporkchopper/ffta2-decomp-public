#include "types.h"

extern u8 *func_020caed0(u32 id);

u8 *func_020cb50c(s32 idx)
{
    u8 *t = func_020caed0(20);
    if (t == 0) {
        return 0;
    }
    if (idx < 822) {
        idx = 822;
    } else if (idx > 850) {
        idx = 850;
    }
    return t + (idx - 642) * 20;
}
