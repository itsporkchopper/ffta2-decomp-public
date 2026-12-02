#include "battle_action.h"

typedef struct { u8 x, y; } TileCoordinateBytePair;

extern s32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern AiActionCandidate *Battle_FindAiAbilityUnitRecord(UnitAiRuntime *aiContext, u32 abilityId, u32 targetUnit);
extern s32 Battle_ClassifyAiAbilityTargetEligibility(UnitAiRuntime *aiContext, u32 targetUnit, u32 abilityId);
extern s8 Array_ReadSignedByteGridCell(UnitAiRuntime *aiContext, s8 *gridBytes, u32 x, u32 y);
extern s32 abs(s32 x);
extern void Array_WriteSignedByteGridCell(UnitAiRuntime *aiContext, s8 *gridBytes, u32 x, u32 y, s32 value, u32 add);

#pragma opt_propagation off
#pragma opt_common_subs off
void Battle_ApplyAiTargetEligibilityToPositionGrid(UnitAiRuntime *aiContext, s8 *eligibilityGrid, u32 targetUnit, u32 abilityId, TileCoordinateBytePair *tilePairs, s32 tileCount)
{
    s32 n;
    s32 ineligibleCellValue;
    u32 targetTileX;
    s32 k;
    s32 targetEligibility;
    AiActionCandidate *abilityUnitRecord;
    u32 tileEligible;
    u32 targetTileY;
    targetTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e) & 0xff;
    targetTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f) & 0xff;
    abilityUnitRecord = Battle_FindAiAbilityUnitRecord(aiContext, abilityId, targetUnit);
    targetEligibility = Battle_ClassifyAiAbilityTargetEligibility(aiContext, targetUnit, abilityId);
    if (targetEligibility == -2) {
        return;
    }
    ineligibleCellValue = -1;
    n = tileCount;
    k = 0;
    goto cond;
body:
    if (tilePairs[k].x >= aiContext->gridWidthTiles) goto next;
    if (tilePairs[k].y >= aiContext->gridHeightTiles) goto next;
    if (Array_ReadSignedByteGridCell(aiContext, eligibilityGrid, tilePairs[k].x, tilePairs[k].y) < 0) goto next;
    {
        tileEligible = 1;
        if (abilityUnitRecord->candidateFlags & 0x10) {
            s32 dx = abs(targetTileX - tilePairs[k].x);
            s32 dy = abs(targetTileY - tilePairs[k].y);
            if (dx + dy <= 2) {
                if (dx == 0 || dy == 0) {
                    tileEligible = 0;
                }
            }
        }
        if (tileEligible != 0 && targetEligibility > 0) {
            Array_WriteSignedByteGridCell(aiContext, eligibilityGrid, tilePairs[k].x, tilePairs[k].y, 2, 1);
        } else {
            Array_WriteSignedByteGridCell(aiContext, eligibilityGrid, tilePairs[k].x, tilePairs[k].y, ineligibleCellValue, 0);
        }
    }
next:
    k++;
cond:
    if (k < n) goto body;
}
