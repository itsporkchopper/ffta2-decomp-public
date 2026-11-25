#include "types.h"

typedef struct { u8 pad[0xc]; u8 *actionContext; u32 f10; u32 battleContext; u32 f18; } DisplacementVisualStateAccess;
typedef struct { DisplacementVisualStateAccess *visualState; u8 *step; } DisplacementVisualCallbackAccess;

extern void BattleVisual_QueueUnitValueIndicators(void *a, void *b, void *c);
extern void BattleVisual_ApplyUnitVisualStateRecord(u32 a, void *b, u32 c, void *d, u32 e, void *f, u32 g, u32 h);
extern s32 Mem_Free(void *p);

s32 BattleVisual_ApplyDisplacementStepVisuals(void *unit, DisplacementVisualCallbackAccess *callbackContext) {
    u8 stateChangeFlags[8];
    BattleVisual_QueueUnitValueIndicators(unit, callbackContext->step, unit);
    BattleVisual_ApplyUnitVisualStateRecord(callbackContext->visualState->battleContext, unit, *(u32 *)(callbackContext->visualState->actionContext + 0x38), callbackContext->step, 0, stateChangeFlags, callbackContext->visualState->f18, 0xff);
    return Mem_Free(callbackContext);
}
