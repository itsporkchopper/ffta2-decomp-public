#include "event_script_opcode.h"
extern void CharaMake_StartTaskIfAbsent(void);
extern void CharaMake_IsMenuTaskAbsent(void);
s32 EventScript_OpStartCharaMakeAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    CharaMake_StartTaskIfAbsent();
    *(void **)(self + 0x1c) = (void *)CharaMake_IsMenuTaskAbsent;
    return 0x15;
}
