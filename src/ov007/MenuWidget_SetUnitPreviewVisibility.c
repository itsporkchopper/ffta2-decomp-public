#include "types.h"
extern void func_0206d518(u32 a);
extern void UnitActor_SetVisibleByUnit(u32 a, u32 b);
#pragma opt_strength_reduction off
void MenuWidget_SetUnitPreviewVisibility(u8 *window, s32 visible)
{
    s32 previewIndex;
    u32 maskValue = 0; if (visible) { maskValue = 0xfc0; } func_0206d518(maskValue);
    previewIndex = 0;
    goto cond;
body:
    {
        u32 unit = *(u32 *)(window + previewIndex * 4 + 0x394);
        if (unit != 0) {
            UnitActor_SetVisibleByUnit(unit, visible != 0 ? 1 : 0);
        }
    }
    previewIndex++;
cond:
    if (previewIndex < window[0x309]) goto body;
}
