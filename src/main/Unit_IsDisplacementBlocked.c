#include "types.h"
extern u32 Unit_GetProperty(void *unit, s32 k);
extern s32 Unit_IsNeukhiaCore(void *unit);
extern s32 Unit_IsNeukhiaWisp(void *o);
extern s32 Unit_UsesThreeByThreeFootprint(void *unit);
extern s32 Unit_UsesThreeByTwoFootprint(void *unit);
extern u32 BattleSlot_GetProperty(u32 battleSlot, s32 k);
BOOL Unit_IsDisplacementBlocked(void *o)
{
    u32 p = Unit_GetProperty(o, 1);
    if (p == 0) return 1;
    if (Unit_IsNeukhiaCore(o)) return 1;
    if (Unit_IsNeukhiaWisp(o)) return 1;
    if (Unit_UsesThreeByThreeFootprint(o)) return 1;
    if (Unit_UsesThreeByTwoFootprint(o)) return 1;
    return (BattleSlot_GetProperty(p, 0x38) & 0x4000) != 0;
}
