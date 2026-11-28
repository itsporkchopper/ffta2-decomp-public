#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 Unit_ResolveSelector(u32 a);
extern void MenuGraphics_EnsureKeyedVisualTask(s32 o, u32 b);
extern void MenuGraphics_StartKeyedVisualExitPhase(s32 o);
extern void MenuGraphics_PollKeyedVisualPhaseComplete(void);
s32 EventScript_OpSetUnitVisualTaskAndWait(EventScriptContext *opcodeContext, u8 *a) {
    S *s = (S *)opcodeContext;
    s32 o = Unit_ResolveSelector(a[2]);
    if (a[4] != 0) MenuGraphics_EnsureKeyedVisualTask(o, a[3]); else MenuGraphics_StartKeyedVisualExitPhase(o);
    s->f1c = MenuGraphics_PollKeyedVisualPhaseComplete;
    s->f8 = o;
    return 0x16;
}
