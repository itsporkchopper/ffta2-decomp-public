#include "event_script_context.h"
extern void Map_ApplySavedAnimationStates(void);
extern s32 Map_AreSavedAnimationWaitsSatisfied(void);
extern void Map_SetQuadGroupVisibleAndSaveState(u32 quadGroupIndex, u32 visible);
s32 EventScript_OpSetQuadVisibilityOrWaitSavedAnimations(EventScriptContext *opcodeContext, u8 *command) {
    if (command[2] == 0xff) {
        Map_ApplySavedAnimationStates();
        opcodeContext->waitPredicate = Map_AreSavedAnimationWaitsSatisfied;
        return 0x15;
    }
    Map_SetQuadGroupVisibleAndSaveState(command[2], command[3] != 0);
    return 0x10;
}
