#include "types.h"

typedef struct { u32 operationOutcomeFlags; u16 stepFlags; u16 pad6; u16 valueEntryCount : 8; u16 createSingleTargetEffect : 1; u8 pad[0x12]; u8 unitFlagRemovalBits[0xc]; u8 unitFlagAdditionBits[1]; } UnitVisualStateRecordAccess;

extern s32 BattleVisual_ApplyUnitStateChangeEffects(s32 battleContext, s32 unit, s32 referenceUnit, void *unitFlagAdditionBits, void *unitFlagRemovalBits, u32 stepFlags, u32 operationOutcomeFlags, u32 h, u32 i, u32 j, u32 k, u32 stateChangeFlagsOut);

s32 BattleVisual_ApplyUnitVisualStateRecord(s32 battleContext, s32 unit, s32 referenceUnit, UnitVisualStateRecordAccess *step, u32 p5, u32 stateChangeFlagsAddress, u32 p7, u16 animationId) {
    return BattleVisual_ApplyUnitStateChangeEffects(battleContext, unit, referenceUnit, step->unitFlagAdditionBits, step->unitFlagRemovalBits, step->stepFlags, step->operationOutcomeFlags, p7, animationId, p5, step->createSingleTargetEffect, stateChangeFlagsAddress);
}
