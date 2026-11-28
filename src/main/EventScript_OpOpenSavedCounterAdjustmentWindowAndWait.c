#include "event_script_opcode.h"
extern void UiWindow_CreateSavedCounterAdjustmentWindow(s32 a);
extern void UiWindow_IsSavedCounterAdjustmentWindowAbsent(void);
s32 EventScript_OpOpenSavedCounterAdjustmentWindowAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    UiWindow_CreateSavedCounterAdjustmentWindow(cmd[2]);
    *(void **)(self + 0x1c) = (void *)UiWindow_IsSavedCounterAdjustmentWindowAbsent;
    return 0x15;
}
