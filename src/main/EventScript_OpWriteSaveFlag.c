#include "event_script_opcode.h"
extern void SaveData_SetFlag(u32, s32);
s32 EventScript_OpWriteSaveFlag(EventScriptContext *scriptContext, u8 *command)
{
    s32 flagValue = command[4] != 0;
    SaveData_SetFlag((u16)(command[2] | (command[3] << 8)), flagValue);
    return 0x10;
}
