#include "event_script_opcode.h"
extern void UiWindow_AdjustDefaultAnimatedNumber(s32 a);
extern void EventScript_PollDefaultNumberAnimation(void);
s32 EventScript_OpAdjustDefaultAnimatedNumberAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    UiWindow_AdjustDefaultAnimatedNumber((s16)(cmd[2] | (cmd[3] << 8)));
    *(void **)(self + 0x1c) = (void *)EventScript_PollDefaultNumberAnimation;
    return 0x15;
}
