#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*fn)(u32);
} Obj;

typedef struct {
    u8 pad[0x40];
    u8 f40_0 : 1;
} Obj2;

extern struct { u8 pad[4]; u8 n4; } data_0211be7c;
extern struct { u32 p0; u32 p4; u32 p8; Obj2 *pc; } data_02127cfc;
extern void EfxAux_FreePlaybackBuffers(Obj2 *);

void EfxAux_RunPlaybackBufferSuspensionTask(Obj *o)
{
    data_0211be7c.n4 = 0x10;
    goto c;
b:
    o->fn(1);
c:
    data_0211be7c.n4--;
    if (data_0211be7c.n4 != 0) goto b;
    EfxAux_FreePlaybackBuffers(data_02127cfc.pc);
    data_02127cfc.pc->f40_0 = 1;
    data_0211be7c.n4 = 0x10;
}
