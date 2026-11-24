#include "types.h"

extern u32 UnitActor_ResolveAnimationResource(void *o, u32 a, u32 b);
extern void *List_FindByKey(void *a, u32 k);
extern u32 func_0203dde0(void *a, void *b, u32 c, u32 d, u32 e, u32 f, u32 g);

typedef struct {
    u8 pad[0x144];
    u32 f144;
} R;

typedef struct {
    u8 pad[0x10];
    R *rec;
} Q;

typedef struct {
    u8 pad[0x78];
    void *f78;
    void *f7c;
    u8 pad2[0xda - 0x80];
    u16 da;
} O;

u32 UnitActor_RequestCachedAnimationLayerChange(u8 *self, O *o, u32 c, u32 d, u16 a5, u16 a6, u32 a7, u32 a8, u32 a9)
{
    u32 key;
    Q *q;
    u32 t = UnitActor_ResolveAnimationResource(o, d, (o->da & 4) != 0);
    key = d | (t << 16);
    q = List_FindByKey(o->f78, key);
    if (q == 0) {
        q = List_FindByKey(o->f7c, key);
    }
    if (q == 0) return 0;
    if (a9 != 0) {
        q->rec->f144 |= 0x20000000;
    } else {
        q->rec->f144 &= ~0x20000000;
    }
    return func_0203dde0(*(void **)(self + 0x25a4), q->rec, c, a5, a6, a7 == 0, a8);
}
