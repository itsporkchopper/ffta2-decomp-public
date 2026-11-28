#include "event_script_opcode.h"
extern u32 Unit_ResolveSelector(u32);
extern s32 EventScript_QueueUnitTurn(u32, u32);
s32 EventScript_OpTurnUnit(EventScriptContext *opcodeContext, u8 *p)
{
    u32 *o = (u32 *)opcodeContext;
    s32 r = EventScript_QueueUnitTurn(Unit_ResolveSelector(p[2]), p[3]);
    if (r == 0) return 0x10;
    o[2] = r;
    return 0x1c;
}
