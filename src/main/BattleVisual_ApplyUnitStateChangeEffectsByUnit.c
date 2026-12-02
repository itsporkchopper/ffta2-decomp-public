#include "types.h"
typedef struct { s32 scaledAnimationSwitchRequested; s32 paletteDesaturationUpdateRequested; } StateChangeEffectFlags;
extern void *Battle_GetContext(void);
extern s32 BattleVisual_ApplyUnitStateChangeEffects(void *, s32, s32, s32, s32, s32, s32, s32, u16, s32, s32, StateChangeEffectFlags *);
extern void UnitActor_QueuePaletteOverrideUpdateByUnit(s32);
extern void UnitActor_QueueSoundEffectByUnit(s32, s32, s32);
s32 BattleVisual_ApplyUnitStateChangeEffectsByUnit(s32 unit, s32 referenceUnit, s32 unitFlagAdditionBits, s32 unitFlagRemovalBits, s32 stepFlags, s32 operationOutcomeFlags, s32 p6, u16 animationId, s32 p8, s32 createSingleTargetEffect)
{
    StateChangeEffectFlags stateChangeFlags;
    s32 fadeRequestIssued = BattleVisual_ApplyUnitStateChangeEffects(Battle_GetContext(), unit, referenceUnit, unitFlagAdditionBits, unitFlagRemovalBits, stepFlags, operationOutcomeFlags, p6, animationId, p8, createSingleTargetEffect, &stateChangeFlags);
    if (stateChangeFlags.paletteDesaturationUpdateRequested != 0) UnitActor_QueuePaletteOverrideUpdateByUnit(unit);
    if (stateChangeFlags.scaledAnimationSwitchRequested != 0) UnitActor_QueueSoundEffectByUnit(unit, 0x4f, 0x18);
    return fadeRequestIssued;
}
