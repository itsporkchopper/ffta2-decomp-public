#include "event_script_context.h"
extern void *Unit_ResolveSelector(s32 selector);
extern s32 EventScript_QueueUnitAnimation(void *unit, u32 animationId, u32 direction, u32 looping, s32 forceLayerPalettes, s32 skipTrailingWait);
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 EventScript_OpQueueUnitAnimation(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 animationOptions = cmd[5];
    void *unit = Unit_ResolveSelector(cmd[2]);
    u8 direction = (animationOptions >> 1) & 0x1f;
    u32 looping = animationOptions & 1;
    s32 queuedAnimationUnit = EventScript_QueueUnitAnimation(unit, (u16)(cmd[3] | (cmd[4] << 8)), direction, looping, 0, 1);
    opcodeContext->waitValue = queuedAnimationUnit;
    return 0x1c;
}
