#include "event_script_context.h"
extern void UiWindow_CreateFiveChoiceWindowIfAbsent(u32 choiceGroupIndex);
extern s32 UiWindow_IsFiveChoiceWindowAbsent(void);
s32 EventScript_OpOpenFiveChoiceWindowAndWait(EventScriptContext *opcodeContext, u8 *command) {
    UiWindow_CreateFiveChoiceWindowIfAbsent(command[2]);
    opcodeContext->waitPredicate = UiWindow_IsFiveChoiceWindowAbsent;
    return 0x15;
}
