#include "event_script_opcode.h"
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpWaitForResourceAndActorQueues(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    *(void **)(self + 0x1c) = (void *)Battle_AreResourceAndActorQueuesEmpty;
    return 0x15;
}
