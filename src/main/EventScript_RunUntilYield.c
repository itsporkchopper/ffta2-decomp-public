#include "event_script_opcode.h"
struct EventScriptContext { void *f0; u32 f4; u32 f8; u32 fc; u32 f10; u8 *f14; };
s32 EventScript_RunUntilYield(EventScriptContext *s)
{
    u32 id;
    s32 r;
    do {
        u8 *q = s->f14 + s->f10;
        id = (u16)(q[0] | (q[1] << 8));
        r = gEventScriptOpcodeHandlers[id].handler(s, q);
        s->f10 += gEventScriptOpcodeTable[id].byteLength;
    } while (r == 0x10);
    return r;
}
