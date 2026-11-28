#include "event_script_opcode.h"
extern void SaveData_SetByteVariable(u32, u32);
s32 EventScript_OpWriteSavedByte(EventScriptContext *scriptContext, u8 *command)
{
    SaveData_SetByteVariable((u16)(command[2] | (command[3] << 8)), command[4]);
    return 0x10;
}
