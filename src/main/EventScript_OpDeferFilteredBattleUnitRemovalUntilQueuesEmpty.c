#include "event_script_opcode.h"
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpDeferFilteredBattleUnitRemovalUntilQueuesEmpty(EventScriptContext *opcodeContext, u8 *command) {
    u8 *self = (u8 *)opcodeContext;
    *(void **)(self + 0x1c) = (void *)Battle_AreResourceAndActorQueuesEmpty;
    *(s32 *)(self + 8) = 1;
    self[0xc] = command[2];
    return 0x1e;
}
