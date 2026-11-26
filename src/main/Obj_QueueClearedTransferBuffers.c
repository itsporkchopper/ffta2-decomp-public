#include "types.h"
typedef struct {
    u8 p0[0x370];
    u8 n0;
    u8 n1;
    u8 p1[0x374 - 0x372];
    u32 h[1];
} O;
typedef struct { u8 p[0x388]; s32 m; } M;
extern void *Mem_AllocByCategory(u32 a, s32 b);
extern void MI_CpuFill8(void *a, s32 b, u32 c);
extern void TransferQueue_PushAndFree(s32 a, u32 b, void *c, u32 d);
void Obj_QueueClearedTransferBuffers(O *o)
{
    s32 i;
    s32 k;
    void *t;
    switch (((M *)o)->m) {
    case 0: k = 0x18; break;
    case 1: k = 0x19; break;
    case 2: k = 0x1a; break;
    case 3: k = 0x1b; break;
    }
    i = 0;
    goto cond;
body:
    t = Mem_AllocByCategory(o->n0 << 1, 0);
    MI_CpuFill8(t, 0, o->n0 << 1);
    TransferQueue_PushAndFree(k, o->h[i], t, o->n0 << 1);
    i++;
cond:
    if (i < o->n1) goto body;
}
