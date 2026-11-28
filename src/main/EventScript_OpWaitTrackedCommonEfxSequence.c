#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 EventScript_IsEffectLoadRequestAccepted(void);
extern s32 EventScript_PollTrackedCommonEfxSequence(u32 a);
s32 EventScript_OpWaitTrackedCommonEfxSequence(EventScriptContext *opcodeContext, u8 *a) {
    S *s = (S *)opcodeContext;
    if (EventScript_IsEffectLoadRequestAccepted() == 0) return 0x10;
    if (EventScript_PollTrackedCommonEfxSequence(a[2]) != 0) return 0x10;
    s->f1c = EventScript_PollTrackedCommonEfxSequence;
    s->f8 = a[2];
    return 0x16;
}
