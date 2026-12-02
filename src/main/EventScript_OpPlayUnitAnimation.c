#include "event_script_context.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern s32 EventScript_QueueUnitAnimation(s32 unit, u16 animationId, s32 direction, s32 looping, s32 forceLayerPalettes, s32 skipTrailingWait);
s32 EventScript_OpPlayUnitAnimation(EventScriptContext *opcodeContext, u8 *command) {
    s32 skipQueueWait;
    u8 * commandCopy;
    EventScriptContext *scriptViewCopy;
    s32 animationOptions;
    s32 unit;
    commandCopy = command; animationOptions = commandCopy[5]; scriptViewCopy = opcodeContext;
    skipQueueWait = (animationOptions >> 7) & 1;
    unit = Unit_ResolveSelector(commandCopy[2]);
    { u8 direction = (animationOptions >> 1) & 0x1f; u8 looping = animationOptions & 1; unit = EventScript_QueueUnitAnimation(unit, commandCopy[3] | (commandCopy[4] << 8), direction, looping, 0, 0); }
    if (unit == 0) return 0x10;
    if (skipQueueWait != 0) return 0x10;
    scriptViewCopy->waitValue = unit;
    return 0x1c;
}
