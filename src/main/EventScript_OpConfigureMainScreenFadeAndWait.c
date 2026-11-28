#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern void Graphics_ConfigureMainScreenFade(u32 a, u32 b, u32 c);
extern s32 Graphics_QueryScreenFadeComplete(u32 a);
s32 EventScript_OpConfigureMainScreenFadeAndWait(EventScriptContext *opcodeContext, u8 *command) {
    S *scriptView = (S *)opcodeContext;
    Graphics_ConfigureMainScreenFade(command[2], command[4], command[3]);
    if (Graphics_QueryScreenFadeComplete(1) != 0) return 0x10;
    scriptView->f1c = Graphics_QueryScreenFadeComplete;
    scriptView->f8 = 1;
    return 0x16;
}
