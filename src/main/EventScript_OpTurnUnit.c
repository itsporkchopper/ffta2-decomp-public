#include "event_script_context.h"
extern u32 Unit_ResolveSelector(u32);
extern s32 EventScript_QueueUnitTurn(u32, u32);
s32 EventScript_OpTurnUnit(EventScriptContext *opcodeContext, u8 *command)
{
    s32 turningUnit = EventScript_QueueUnitTurn(Unit_ResolveSelector(command[2]), command[3]);
    if (turningUnit == 0) return 0x10;
    opcodeContext->waitValue = turningUnit;
    return 0x1c;
}
