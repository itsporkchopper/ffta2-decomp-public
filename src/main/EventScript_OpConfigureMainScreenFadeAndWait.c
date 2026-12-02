#include "event_script_context.h"
extern void Graphics_ConfigureMainScreenFade(u32 mode, u32 targetPercent, u32 frameCount);
extern s32 Graphics_QueryScreenFadeComplete(s32 screenSelection);
s32 EventScript_OpConfigureMainScreenFadeAndWait(EventScriptContext *opcodeContext, u8 *command) {
    Graphics_ConfigureMainScreenFade(command[2], command[4], command[3]);
    if (Graphics_QueryScreenFadeComplete(1) != 0) return 0x10;
    opcodeContext->waitPredicate = Graphics_QueryScreenFadeComplete;
    opcodeContext->waitValue = 1;
    return 0x16;
}
