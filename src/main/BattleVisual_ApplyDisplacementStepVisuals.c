#include "battle_action.h"

typedef struct { u8 pad[0xc]; BattleActionResult *actionContext; u32 f10; u32 battleContext; u32 f18; } DisplacementVisualStateAccess;
typedef struct { DisplacementVisualStateAccess *visualState; u8 *step; } DisplacementVisualCallbackAccess;

extern void BattleVisual_QueueUnitValueIndicators(void *unit, void *step, void *referenceUnit);
extern void BattleVisual_ApplyUnitVisualStateRecord(u32 battleContext, void *unit, u32 referenceUnit, void *step, u32 e, void *stateChangeFlagsAddress, u32 g, u32 animationId);
extern s32 Mem_Free(void *ptr);

s32 BattleVisual_ApplyDisplacementStepVisuals(void *unit, DisplacementVisualCallbackAccess *callbackContext) {
    u8 stateChangeFlags[8];
    BattleVisual_QueueUnitValueIndicators(unit, callbackContext->step, unit);
    BattleVisual_ApplyUnitVisualStateRecord(callbackContext->visualState->battleContext, unit, callbackContext->visualState->actionContext->actingUnit, callbackContext->step, 0, stateChangeFlags, callbackContext->visualState->f18, 0xff);
    return Mem_Free(callbackContext);
}
