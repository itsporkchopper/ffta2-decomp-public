#include "event_script_opcode.h"
extern void EventScript_DispatchValueQuery(u32, u32, u32, u32);
extern void EventScript_SetResult(void);
s32 EventScript_OpQueryBinaryValue(EventScriptContext *scriptContext, u8 *command)
{
    EventScript_DispatchValueQuery(command[2], (u16)(command[3] | (command[4] << 8)), (u16)(command[5] | (command[6] << 8)), 0);
    EventScript_SetResult();
    return 0x10;
}
