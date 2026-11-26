#include "types.h"
extern void func_0206d518(u32 a);
extern void UnitActor_SetVisibleByUnit(u32 a, u32 b);
#pragma opt_strength_reduction off
void MenuWidget_SetUnitPreviewVisibility(u8 *a, s32 b)
{
    s32 i;
    u32 m = 0; if (b) { m = 0xfc0; } func_0206d518(m);
    i = 0;
    goto cond;
body:
    {
        u32 p = *(u32 *)(a + i * 4 + 0x394);
        if (p != 0) {
            UnitActor_SetVisibleByUnit(p, b != 0 ? 1 : 0);
        }
    }
    i++;
cond:
    if (i < a[0x309]) goto body;
}
