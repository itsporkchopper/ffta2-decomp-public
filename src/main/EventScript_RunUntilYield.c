#include "types.h"
typedef struct { void *f0; u32 f4; u32 f8; u32 fc; u32 f10; u8 *f14; } S;
typedef s32 (*Fn)(S *, u8 *);
extern const u32 gEventScriptOpcodeHandlers[][2];
extern const u32 gEventScriptOpcodeTable[][2];
s32 EventScript_RunUntilYield(S *s)
{
    u32 id;
    s32 r;
    do {
        u8 *q = s->f14 + s->f10;
        id = (u16)(q[0] | (q[1] << 8));
        r = ((Fn)gEventScriptOpcodeHandlers[id][0])(s, q);
        s->f10 += gEventScriptOpcodeTable[id][0];
    } while (r == 0x10);
    return r;
}
