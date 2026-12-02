#include "event_script_context.h"
extern void UiWindow_CreateSavedCounterAdjustmentWindow(s32 adjustmentRecordId);
extern s32 UiWindow_IsSavedCounterAdjustmentWindowAbsent(void);
s32 EventScript_OpOpenSavedCounterAdjustmentWindowAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    UiWindow_CreateSavedCounterAdjustmentWindow(cmd[2]);
    opcodeContext->waitPredicate = UiWindow_IsSavedCounterAdjustmentWindowAbsent;
    return 0x15;
}
