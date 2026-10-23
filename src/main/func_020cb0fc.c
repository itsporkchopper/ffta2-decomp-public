#include "types.h"
extern u32 *func_020caed0(s32 n);
u32 *func_020cb0fc(s32 i)
{
    u32 *t = func_020caed0(7);
    if (t == 0) return 0;
    if (i < 0x353) i = 0x353;
    else if (i > 0x353 + 0x27) i = 0x353 + 0x27;
    return &t[i - 0x353];
}
