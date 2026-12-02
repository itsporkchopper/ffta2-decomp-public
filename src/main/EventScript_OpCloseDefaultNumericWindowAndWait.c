#include "event_script_context.h"
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern s32 EventScript_IsDefaultNumericWindowClosed(void);
s32 EventScript_OpCloseDefaultNumericWindowAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    UiWindow_RequestDefaultNumericWindowClose();
    opcodeContext->waitPredicate = EventScript_IsDefaultNumericWindowClosed;
    return 0x15;
}
