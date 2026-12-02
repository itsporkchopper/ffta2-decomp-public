#include "event_script_context.h"
extern s32 Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpWaitForResourceAndActorQueues(EventScriptContext *opcodeContext, u8 *cmd) {
    opcodeContext->waitPredicate = Battle_AreResourceAndActorQueuesEmpty;
    return 0x15;
}
