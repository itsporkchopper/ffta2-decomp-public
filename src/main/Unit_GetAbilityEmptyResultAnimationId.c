#include "types.h"
typedef struct { u8 pad[0xc]; u16 hc; } A;
extern A *SystemData_GetAbilityVisualEntry(s32 k);
extern s32 Unit_TestFlagSafe(u32 o, s32 k);
extern s32 Unit_TestFlag(u32 o, s32 k);
u32 Unit_GetAbilityEmptyResultAnimationId(u32 o, s32 k)
{
    A *a = SystemData_GetAbilityVisualEntry(k);
    if (Unit_TestFlagSafe(o, 2) != 0) return 0xff;
    if (Unit_TestFlag(o, 9) != 0 || Unit_TestFlag(o, 0x18) != 0) return 0xff;
    return a->hc;
}
