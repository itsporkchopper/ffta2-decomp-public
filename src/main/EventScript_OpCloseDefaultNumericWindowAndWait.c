#include "event_script_opcode.h"
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void EventScript_IsDefaultNumericWindowClosed(void);
s32 EventScript_OpCloseDefaultNumericWindowAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    UiWindow_RequestDefaultNumericWindowClose();
    *(void **)(self + 0x1c) = (void *)EventScript_IsDefaultNumericWindowClosed;
    return 0x15;
}
