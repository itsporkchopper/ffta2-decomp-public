#include "types.h"
extern const u32 gEventScriptOpcodeTable[][2];
extern void EventScript_Fork(void *a, u32 b, u32 c);
s32 EventScript_OpForkThread(void *s, u8 *p)
{
    EventScript_Fork(s, (p[3] | (p[4] << 8) | (p[5] << 16) | (p[6] << 24)) + gEventScriptOpcodeTable[p[0] | (p[1] << 8)][0], p[2]);
    return 0x10;
}
