#include "types.h"
extern u32 Unit_GetProperty(void *o, s32 k);
extern s32 Unit_IsType89(void *o);
extern s32 Unit_IsType8A(void *o);
extern s32 Unit_UsesThreeByThreeFootprint(void *o);
extern s32 Unit_UsesThreeByTwoFootprint(void *o);
extern u32 BattleSlot_GetProperty(u32 a, s32 k);
BOOL Unit_IsDisplacementBlocked(void *o)
{
    u32 p = Unit_GetProperty(o, 1);
    if (p == 0) return 1;
    if (Unit_IsType89(o)) return 1;
    if (Unit_IsType8A(o)) return 1;
    if (Unit_UsesThreeByThreeFootprint(o)) return 1;
    if (Unit_UsesThreeByTwoFootprint(o)) return 1;
    return (BattleSlot_GetProperty(p, 0x38) & 0x4000) != 0;
}
