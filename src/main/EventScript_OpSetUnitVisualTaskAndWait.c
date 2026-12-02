#include "event_script_context.h"
extern s32 Unit_ResolveSelector(u32 selector);
extern void MenuGraphics_EnsureKeyedVisualTask(s32 unitAddress, u32 visualVariantIndex);
extern void MenuGraphics_StartKeyedVisualExitPhase(s32 visualKey);
extern BOOL MenuGraphics_PollKeyedVisualPhaseComplete(u32 visualKey);
s32 EventScript_OpSetUnitVisualTaskAndWait(EventScriptContext *opcodeContext, u8 *command) {
    s32 unit = Unit_ResolveSelector(command[2]);
    if (command[4] != 0) MenuGraphics_EnsureKeyedVisualTask(unit, command[3]); else MenuGraphics_StartKeyedVisualExitPhase(unit);
    opcodeContext->waitPredicate = MenuGraphics_PollKeyedVisualPhaseComplete;
    opcodeContext->waitValue = unit;
    return 0x16;
}
