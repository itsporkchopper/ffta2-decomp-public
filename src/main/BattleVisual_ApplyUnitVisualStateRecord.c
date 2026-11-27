#include "types.h"

typedef struct { u32 f0; u16 f4; u16 pad6; u16 valueEntryCount : 8; u16 f8_9 : 1; u8 pad[0x12]; u8 f1c[0xc]; u8 f28[1]; } UnitVisualStateRecordAccess;

extern s32 BattleVisual_ApplyUnitStateChangeEffects(s32 a, s32 b, s32 c, void *d, void *e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 l);

s32 BattleVisual_ApplyUnitVisualStateRecord(s32 battleContext, s32 unit, s32 referenceUnit, UnitVisualStateRecordAccess *step, u32 p5, u32 stateChangeFlagsAddress, u32 p7, u16 animationId) {
    return BattleVisual_ApplyUnitStateChangeEffects(battleContext, unit, referenceUnit, step->f28, step->f1c, step->f4, step->f0, p7, animationId, p5, step->f8_9, stateChangeFlagsAddress);
}
