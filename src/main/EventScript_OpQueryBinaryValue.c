#include "event_script_opcode.h"
extern s32 EventScript_DispatchValueQuery(u32, u32, u32, u32);
extern void EventScript_SetResult(u32 scriptResult);
s32 EventScript_OpQueryBinaryValue(EventScriptContext *scriptContext, u8 *command)
{
    EventScript_SetResult(EventScript_DispatchValueQuery(command[2], (u16)(command[3] | (command[4] << 8)), (u16)(command[5] | (command[6] << 8)), 0));
    return 0x10;
}
