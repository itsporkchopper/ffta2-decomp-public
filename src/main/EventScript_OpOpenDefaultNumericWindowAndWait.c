#include "event_script_opcode.h"
extern void UiWindow_GetOrCreateNumericWindowWithDefaults(s32 a);
extern void EventScript_IsDefaultNumericWindowReady(void);
s32 EventScript_OpOpenDefaultNumericWindowAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    UiWindow_GetOrCreateNumericWindowWithDefaults(cmd[2]);
    *(void **)(self + 0x1c) = (void *)EventScript_IsDefaultNumericWindowReady;
    return 0x15;
}
