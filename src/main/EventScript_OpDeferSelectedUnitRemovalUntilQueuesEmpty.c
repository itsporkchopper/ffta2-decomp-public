#include "event_script_opcode.h"
extern void Battle_AreResourceAndActorQueuesEmpty(void);
s32 EventScript_OpDeferSelectedUnitRemovalUntilQueuesEmpty(EventScriptContext *opcodeContext, u8 *command)
{
    u8 *scriptView = (u8 *)opcodeContext;
    *(u32 *)(scriptView + 0x1c) = (u32)Battle_AreResourceAndActorQueuesEmpty;
    scriptView[0xc] = command[2];
    return 0x1e;
}
