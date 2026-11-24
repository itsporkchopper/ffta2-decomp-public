#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_EvaluateEquipmentLearningProgress(u8 *o, s32 a, s32 b);
#pragma opt_strength_reduction off
BOOL func_020bc078(s32 a, s32 b) {
    u8 *o;
    s32 i;
    s32 r;
    o = UnitRoster_GetArray();
    r = 0;
    i = 0;
    goto cond;
body:
    if (Unit_EvaluateEquipmentLearningProgress(o, a, b) != 0) r = 1;
    i++;
    o += 0x11c;
cond:
    if (i < 0x18) goto body;
    return r;
}
