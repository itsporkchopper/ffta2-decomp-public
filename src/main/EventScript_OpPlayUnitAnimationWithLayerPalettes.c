#include "event_script_context.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern s32 EventScript_QueueUnitAnimation(s32 unit, u16 animationId, s32 direction, s32 looping, s32 forceLayerPalettes, s32 skipTrailingWait);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
static inline s32 z(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }
s32 EventScript_OpPlayUnitAnimationWithLayerPalettes(EventScriptContext *opcodeContext, u8 *command) {
    s32 animationOptions = command[5];
    s32 unit = Unit_ResolveSelector(command[2]);
    { u8 direction = (animationOptions >> 1) & 0x1f; u8 looping = animationOptions & 1; unit = EventScript_QueueUnitAnimation(unit, command[3] | (command[4] << 8), direction, looping, 1, 0); }
    if (z(unit)) return 0x10;
    opcodeContext->waitValue = unit;
    return 0x1c;
}
