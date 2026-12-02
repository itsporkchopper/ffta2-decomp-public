#include "types.h"
extern u32 Unit_TestFlag(u32, u32);
extern u8 Battle_GetDirectionTowardNearestFilteredUnitOrRandom(u32 unit, s32 sourceTileX, s32 sourceTileY);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_AreOnOpposingSides(u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
s32 Battle_GetPreferredUnitFacingDirection(u32 unit, s32 sourceTileX, s32 sourceTileY)
{
    u32 candidateUnits[12];
    u32 preferredFacingUnit;
    s32 candidateUnitCount, candidateUnitIndex;
    s32 deltaX, deltaY;
    if (Unit_TestFlag(unit, 0x1d) != 0 || Unit_TestFlag(unit, 0x1e) != 0) {
        return Battle_GetDirectionTowardNearestFilteredUnitOrRandom(unit, sourceTileX, sourceTileY);
    }
    candidateUnitCount = UnitList_CollectUnits(5, 0, candidateUnits, 0xc);
    preferredFacingUnit = 0;
    candidateUnitIndex = 0;
    goto cond;
body:
    {
        u32 candidateUnitFlagsBit1Set = (Unit_GetProperty(candidateUnits[candidateUnitIndex], 8) & 2) != 0 ? 1 : 0;
        if (candidateUnitFlagsBit1Set != 0) {
            if (Unit_AreOnOpposingSides(unit, candidateUnits[candidateUnitIndex]) == 0) {
                preferredFacingUnit = candidateUnits[candidateUnitIndex];
                goto done;
            }
        }
    }
    if (Unit_AreOnOpposingSides(unit, candidateUnits[candidateUnitIndex]) == 0 && preferredFacingUnit == 0) preferredFacingUnit = candidateUnits[candidateUnitIndex];
    candidateUnitIndex++;
cond:
    if (candidateUnitIndex < candidateUnitCount) goto body;
done:
    if (preferredFacingUnit == 0) {
        return Battle_GetDirectionTowardNearestFilteredUnitOrRandom(unit, sourceTileX, sourceTileY);
    }
    if (preferredFacingUnit == unit) {
        return Battle_GetDirectionTowardNearestFilteredUnitOrRandom(unit, sourceTileX, sourceTileY);
    }
    deltaX = (s8)((s8)Unit_GetBattleSlotProperty(preferredFacingUnit, 0x2e) - (s8)sourceTileX);
    deltaY = (s8)((s8)Unit_GetBattleSlotProperty(preferredFacingUnit, 0x2f) - (s8)sourceTileY);
    return Dir_FromDelta(deltaX, deltaY);
}
