#include "types.h"

typedef struct T {
    u8 pad[0x10];
    u8 f10;
    u8 f11;
    u16 f12;
    void *f14;
    void *f18;
} T;

typedef struct V {
    u16 x, y, z;
} V;

typedef struct R {
    void *f0;
    void *f4;
    void *f8;
    V v;
    u8 f12;
    u8 f13;
} R;

extern T *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern R *Mem_AllocHeap5(u32);
extern void UnitActor_RunPairedFadeInTask(void);
extern void UnitActor_RunPairedFadeRelocationTask(void);

void UnitActor_QueuePairedFadeTransition(void *a, void *b, void *c, V *d, u8 e, u8 f, s32 g)
{
    R *r = Mem_AllocHeap5(0x14);
    T *t;
    r->f4 = b;
    r->f8 = c;
    r->f0 = a;
    if (d != 0) {
        r->v = *d;
    }
    r->f13 = e;
    r->f12 = f;
    t = UnitActor_EnqueueCommand(a, c);
    t->f10 = 6;
    t->f12 = 1;
    t->f11 = UnitActor_GetDirection(c);
    t->f14 = g ? (void *)UnitActor_RunPairedFadeInTask : (void *)UnitActor_RunPairedFadeRelocationTask;
    t->f18 = r;
    t = UnitActor_EnqueueCommand(a, c);
    t->f10 = 7;
    t->f12 = 1;
}
