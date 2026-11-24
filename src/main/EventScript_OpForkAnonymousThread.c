#include "types.h"
extern const u32 gEventScriptOpcodeTable[][2];
extern void EventScript_Fork(void *a, u32 b, u32 c);
s32 EventScript_OpForkAnonymousThread(void *s, u8 *p)
{
    EventScript_Fork(s, (p[2] | (p[3] << 8) | (p[4] << 16) | (p[5] << 24)) + gEventScriptOpcodeTable[p[0] | (p[1] << 8)][0], 0x80);
    return 0x10;
}
