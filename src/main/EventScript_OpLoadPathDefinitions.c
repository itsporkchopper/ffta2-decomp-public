#include "types.h"
extern const u32 gEventScriptOpcodeTable[][2];
extern void EventPath_LoadDefinitions(u32);
s32 EventScript_OpLoadPathDefinitions(u32 *o, u8 *p)
{
    u32 t = gEventScriptOpcodeTable[p[0] | (p[1] << 8)][0];
    u32 w = p[2] | (p[3] << 8) | (p[4] << 16) | (p[5] << 24);
    EventPath_LoadDefinitions((w + t) + (o[5] + o[4]));
    return 0x10;
}
