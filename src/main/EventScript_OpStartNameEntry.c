#include "event_script_opcode.h"
extern void System_NoOpBeforeNameEntryOrWirelessUi(void);
extern void NameEntry_StartWithOverlay(s32 a);
extern void NameEntry_PollAndReleaseOverlay(void);
extern void EventScript_NoOpNameEntryCompletionCallback(void);
s32 EventScript_OpStartNameEntry(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *context = (u8 *)opcodeContext;
    System_NoOpBeforeNameEntryOrWirelessUi();
    NameEntry_StartWithOverlay(cmd[2]);
    *(void **)(context + 0x1c) = (void *)NameEntry_PollAndReleaseOverlay;
    *(void **)(context + 8) = (void *)EventScript_NoOpNameEntryCompletionCallback;
    return 0x15;
}
