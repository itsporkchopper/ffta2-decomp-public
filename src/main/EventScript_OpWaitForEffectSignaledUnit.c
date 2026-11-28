#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern s32 Unit_ResolveSelector(u32 a);
s32 EventScript_OpWaitForEffectSignaledUnit(EventScriptContext *opcodeContext, u8 *command) {
    S *scriptView = (S *)opcodeContext;
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    if (command[2] == 0) scriptView->f8 = -1; else scriptView->f8 = Unit_ResolveSelector(command[2]);
    return 0x22;
}
