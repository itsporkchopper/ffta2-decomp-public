#include "types.h"
typedef struct { u32 f0, f4, queriedValue, operationOutcomeFlags; u16 displacementAnimationId; u8 pad[0x6]; u8 unitFlagAdditionBits[0xc]; u8 unitFlagRemovalBits[4]; } S;
extern u32 Battle_GetUnitBySlotIndex(u32);
extern s32 BattleVisual_ApplyUnitStateChangeEffectsByUnit(u32, u32, void *, void *, u32, u32, u32, u32, u32, u32);
extern u32 Unit_GetDirection(u32);
extern void UnitActor_QueueAnimationByUnit(u32, u32, u32, u32, u32);
extern void UnitActor_QueueAnimationWaitByUnit(u32);
extern void BattleVisual_QueueUnitValueIndicator(u32, u32, u32, u32);
s32 BattleMapObject_ApplyTileInteractionUnitEffects(S *interactionRecord, u32 unitSlotIndex)
{
    u32 unit = Battle_GetUnitBySlotIndex(unitSlotIndex);
    if (BattleVisual_ApplyUnitStateChangeEffectsByUnit(unit, unit, interactionRecord->unitFlagAdditionBits, interactionRecord->unitFlagRemovalBits, 0, interactionRecord->operationOutcomeFlags, 0, interactionRecord->displacementAnimationId, 1, 0) == 0) {
        u32 direction = Unit_GetDirection(unit);
        UnitActor_QueueAnimationByUnit(unit, interactionRecord->displacementAnimationId, direction, 0, 0);
    }
    UnitActor_QueueAnimationWaitByUnit(unit);
    if (interactionRecord->operationOutcomeFlags & 0xc) BattleVisual_QueueUnitValueIndicator(unit, interactionRecord->queriedValue, 0, 0);
    return -1;
}
