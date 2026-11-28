#include "event_script_opcode.h"
extern u32 Unit_ResolveSelector(u32);
extern s32 EventScript_QueueUnitTurn(u32, u32);
s32 EventScript_OpTurnUnit(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    s32 r = EventScript_QueueUnitTurn(Unit_ResolveSelector(command[2]), command[3]);
    if (r == 0) return 0x10;
    scriptView[2] = r;
    return 0x1c;
}
