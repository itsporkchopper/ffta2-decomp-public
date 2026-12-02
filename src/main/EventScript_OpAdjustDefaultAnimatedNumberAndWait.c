#include "event_script_context.h"
extern void UiWindow_AdjustDefaultAnimatedNumber(s32 delta);
extern BOOL EventScript_PollDefaultNumberAnimation(void);
s32 EventScript_OpAdjustDefaultAnimatedNumberAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    UiWindow_AdjustDefaultAnimatedNumber((s16)(cmd[2] | (cmd[3] << 8)));
    opcodeContext->waitPredicate = EventScript_PollDefaultNumberAnimation;
    return 0x15;
}
