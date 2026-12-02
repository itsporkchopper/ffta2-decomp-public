#include "event_script_context.h"
extern void System_NoOpBeforeNameEntryOrWirelessUi(void);
extern void NameEntry_StartWithOverlay(s32 mode);
extern s32 NameEntry_PollAndReleaseOverlay(void);
extern void EventScript_NoOpNameEntryCompletionCallback(void);
s32 EventScript_OpStartNameEntry(EventScriptContext *opcodeContext, u8 *cmd) {
    System_NoOpBeforeNameEntryOrWirelessUi();
    NameEntry_StartWithOverlay(cmd[2]);
    opcodeContext->waitPredicate = NameEntry_PollAndReleaseOverlay;
    opcodeContext->waitValue = (u32)EventScript_NoOpNameEntryCompletionCallback;
    return 0x15;
}
