#include "event_script_context.h"
extern void UiWindow_GetOrCreateNumericWindowWithDefaults(s32 displayType);
extern s32 EventScript_IsDefaultNumericWindowReady(void);
s32 EventScript_OpOpenDefaultNumericWindowAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    UiWindow_GetOrCreateNumericWindowWithDefaults(cmd[2]);
    opcodeContext->waitPredicate = EventScript_IsDefaultNumericWindowReady;
    return 0x15;
}
