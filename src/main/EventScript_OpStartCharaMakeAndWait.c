#include "event_script_context.h"
extern void CharaMake_StartTaskIfAbsent(void);
extern s32 CharaMake_IsMenuTaskAbsent(void);
s32 EventScript_OpStartCharaMakeAndWait(EventScriptContext *opcodeContext, u8 *cmd) {
    CharaMake_StartTaskIfAbsent();
    opcodeContext->waitPredicate = CharaMake_IsMenuTaskAbsent;
    return 0x15;
}
