#include "event_script_opcode.h"
extern void EventPath_Concatenate(u32, u32, u32);
s32 EventScript_OpConcatenatePaths(EventScriptContext *o, u8 *p)
{
    EventPath_Concatenate(p[2] & 0xf, p[3] & 0xf, (p[3] >> 4) & 0xf);
    return 0x10;
}
