#pragma opt_propagation off
#include "types.h"

typedef struct {
    u8 *start;
    u8 *end;
} Range;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 start;
    u32 end;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    u16 f34;
    u16 f36;
} Obj;

extern void NNSi_FndInitHeapHead(Obj *o, u32 id, u32 start, u32 end, u16 group);
extern u8 *ExpHeap_InitBlock(Range *r, u16 magic);

Obj *func_0201aa7c(Obj *o, u32 end, u16 group)
{
    Range r;
    u32 z;

    NNSi_FndInitHeapHead(o, 0x45585048, (u32)o + 0x38, end, group);
    z = 0;
    o->f34 = z;
    z &= ~1;
    o->f36 = z;
    r.start = (u8 *)o->start;
    r.end = (u8 *)o->end;
    o->f24 = (u32)ExpHeap_InitBlock(&r, 0x4652);
    o->f28 = o->f24;
    o->f2c = 0;
    o->f30 = 0;
    return o;
}
