#include "types.h"
BOOL BattleVisual_IsNumericDisplayNode(u8 *p)
{
    u32 v = *(u32 *)(p + 0xc);
    s32 f = 1;
    if (v != 1 && v != 0) f = 0;
    if (f != 0) return 1;
    return 0;
}
