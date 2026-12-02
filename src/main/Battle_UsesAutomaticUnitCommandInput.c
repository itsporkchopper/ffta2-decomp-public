#include "types.h"
#include "unit.h"
extern s32 Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 Unit_TestFlag(u32 unit, s32 flagIndex);
static inline BOOL c4(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }
static inline BOOL c1(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
BOOL Battle_UsesAutomaticUnitCommandInput(u32 unit)
{
    BOOL unitFlagsBit2Set = c4(unit);
    BOOL aiProgramForcingFlagSet;
    BOOL usesAutomaticInput;
    { BOOL unitFlagsBit0Set = c1(unit); if (unitFlagsBit0Set | unitFlagsBit2Set) usesAutomaticInput = 1; else usesAutomaticInput = 0; }
    aiProgramForcingFlagSet = 0;
    if (Unit_TestFlag(unit, 0x1e) != 0 || Unit_TestFlag(unit, 0x1d) != 0 || Unit_TestFlag(unit, 0xa) != 0) aiProgramForcingFlagSet = 1;
    if (aiProgramForcingFlagSet != 0) usesAutomaticInput = 1;
    return usesAutomaticInput != 0;
}
