#include "event_script_opcode.h"
extern void Map_ResetAndStopTextureAnimation(u32 animationId);
extern u32 *Map_GetSavedAnimationStateByIndex(u32 i);
s32 EventScript_OpStopMapTextureAnimation(EventScriptContext *self, u8 *command) {
    u32 *savedState;
    Map_ResetAndStopTextureAnimation(command[2]);
    savedState = Map_GetSavedAnimationStateByIndex(command[2]);
    *savedState = (*savedState & ~0x30000) | 0x100000;
    return 0x10;
}
