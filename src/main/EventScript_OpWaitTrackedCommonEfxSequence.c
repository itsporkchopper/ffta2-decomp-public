#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern s32 EventScript_PollTrackedCommonEfxSequence(u32 a);
s32 EventScript_OpWaitTrackedCommonEfxSequence(EventScriptContext *opcodeContext, u8 *command) {
    S *scriptView = (S *)opcodeContext;
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    if (EventScript_PollTrackedCommonEfxSequence(command[2]) != 0) return 0x10;
    scriptView->f1c = EventScript_PollTrackedCommonEfxSequence;
    scriptView->f8 = command[2];
    return 0x16;
}
