#include "types.h"
#include "battle_action.h"

extern s32 Unit_TestFlag(u32, s32);
extern s32 UnitList_CollectUnits(s32, s32, void *, s32);
extern s32 Unit_AreOnOpposingSides(u32, s32);
extern void *Unit_GetProperty(s32, s32);
extern s32 BitArray_Test(void *, s32);
extern s32 SystemData_TestTable20Record204EvenBit(s32);

s32 Battle_HasFilteredUnitWithTable20Record204Flag(UnitAiRuntime *aiContext)
{
    s32 unitList[12];
    s32 unitCount, i, j, flag0x1eSet;
    void *unitFlagBits;
    if (Unit_TestFlag(aiContext->actingUnit, 0x1d) != 0) return 0;
    if (Unit_TestFlag(aiContext->actingUnit, 0xa) != 0) return 0;
    flag0x1eSet = Unit_TestFlag(aiContext->actingUnit, 0x1e);
    unitCount = UnitList_CollectUnits(5, 0, unitList, 0xc);
    i = 0;
    goto icond;
ibody:
    if (flag0x1eSet != 0) {
        if (Unit_AreOnOpposingSides(aiContext->actingUnit, unitList[i]) == 0) goto next;
    } else {
        if (Unit_AreOnOpposingSides(aiContext->actingUnit, unitList[i]) != 0) goto next;
    }
    unitFlagBits = Unit_GetProperty(unitList[i], 0x27);
    j = 0;
    goto jcond;
jbody:
    if (BitArray_Test(unitFlagBits, j) != 0) {
        if (SystemData_TestTable20Record204EvenBit(j) != 0) return 1;
    }
    j++;
jcond:
    if (j < 0x49) goto jbody;
next:
    i++;
icond:
    if (i < unitCount) goto ibody;
    return 0;
}
