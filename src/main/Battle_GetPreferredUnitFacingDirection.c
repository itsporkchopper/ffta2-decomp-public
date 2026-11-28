#include "types.h"
extern u32 Unit_TestFlag(u32, u32);
extern void Battle_GetDirectionTowardNearestFilteredUnitOrRandom(u32, u32, u32);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_HaveDifferentUnitFlagsBit0(u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern void Dir_FromDelta(s32, s32);
void Battle_GetPreferredUnitFacingDirection(u32 unit, s32 sourceTileX, s32 sourceTileY)
{
    u32 candidateUnits[12];
    u32 preferredFacingUnit;
    s32 candidateUnitCount, candidateUnitIndex;
    s32 dx, dy;
    if (Unit_TestFlag(unit, 0x1d) != 0 || Unit_TestFlag(unit, 0x1e) != 0) {
        Battle_GetDirectionTowardNearestFilteredUnitOrRandom(unit, sourceTileX, sourceTileY);
        return;
    }
    candidateUnitCount = UnitList_CollectUnits(5, 0, candidateUnits, 0xc);
    preferredFacingUnit = 0;
    candidateUnitIndex = 0;
    goto cond;
body:
    {
        u32 flag = (Unit_GetProperty(candidateUnits[candidateUnitIndex], 8) & 2) != 0 ? 1 : 0;
        if (flag != 0) {
            if (Unit_HaveDifferentUnitFlagsBit0(unit, candidateUnits[candidateUnitIndex]) == 0) {
                preferredFacingUnit = candidateUnits[candidateUnitIndex];
                goto done;
            }
        }
    }
    if (Unit_HaveDifferentUnitFlagsBit0(unit, candidateUnits[candidateUnitIndex]) == 0 && preferredFacingUnit == 0) preferredFacingUnit = candidateUnits[candidateUnitIndex];
    candidateUnitIndex++;
cond:
    if (candidateUnitIndex < candidateUnitCount) goto body;
done:
    if (preferredFacingUnit == 0) {
        Battle_GetDirectionTowardNearestFilteredUnitOrRandom(unit, sourceTileX, sourceTileY);
        return;
    }
    if (preferredFacingUnit == unit) {
        Battle_GetDirectionTowardNearestFilteredUnitOrRandom(unit, sourceTileX, sourceTileY);
        return;
    }
    dx = (s8)((s8)Unit_GetBattleSlotProperty(preferredFacingUnit, 0x2e) - (s8)sourceTileX);
    dy = (s8)((s8)Unit_GetBattleSlotProperty(preferredFacingUnit, 0x2f) - (s8)sourceTileY);
    Dir_FromDelta(dx, dy);
}
