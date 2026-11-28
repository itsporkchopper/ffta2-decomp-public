#include "event_script_opcode.h"
extern void SaveData_SetByteVariable(u32, u32);
s32 EventScript_OpWriteSavedByte(EventScriptContext *o, u8 *p)
{
    SaveData_SetByteVariable((u16)(p[2] | (p[3] << 8)), p[4]);
    return 0x10;
}
