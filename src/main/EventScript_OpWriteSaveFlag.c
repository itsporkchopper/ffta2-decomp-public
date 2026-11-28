#include "event_script_opcode.h"
extern void SaveData_SetFlag(u32, s32);
s32 EventScript_OpWriteSaveFlag(EventScriptContext *o, u8 *p)
{
    s32 f = p[4] != 0;
    SaveData_SetFlag((u16)(p[2] | (p[3] << 8)), f);
    return 0x10;
}
