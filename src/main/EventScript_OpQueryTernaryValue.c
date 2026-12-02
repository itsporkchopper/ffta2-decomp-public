#include "event_script_opcode.h"
extern s32 EventScript_DispatchValueQuery(u32, u32, u32, u32);
extern void EventScript_SetResult(u32 scriptResult);
s32 EventScript_OpQueryTernaryValue(EventScriptContext *scriptContext, u8 *command)
{
    EventScript_SetResult(EventScript_DispatchValueQuery(command[2], (u16)(command[3] | (command[4] << 8)), (u16)(command[5] | (command[6] << 8)), (u16)(command[7] | (command[8] << 8))));
    return 0x10;
}
