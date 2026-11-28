#include "event_script_opcode.h"
typedef struct { u32 p0[2]; u32 f8; u32 pc[4]; void *f1c; } S;
extern s32 Unit_ResolveSelector(u32 a);
extern void MenuGraphics_EnsureKeyedVisualTask(s32 o, u32 b);
extern void MenuGraphics_StartKeyedVisualExitPhase(s32 o);
extern void MenuGraphics_PollKeyedVisualPhaseComplete(void);
s32 EventScript_OpSetUnitVisualTaskAndWait(EventScriptContext *opcodeContext, u8 *command) {
    S *scriptView = (S *)opcodeContext;
    s32 o = Unit_ResolveSelector(command[2]);
    if (command[4] != 0) MenuGraphics_EnsureKeyedVisualTask(o, command[3]); else MenuGraphics_StartKeyedVisualExitPhase(o);
    scriptView->f1c = MenuGraphics_PollKeyedVisualPhaseComplete;
    scriptView->f8 = o;
    return 0x16;
}
