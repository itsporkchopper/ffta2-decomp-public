#include "types.h"

typedef struct T {
    u8 pad[0x10];
    u8 f10;
    u8 f11;
    u16 f12;
    void *f14;
    void *f18;
} T;

typedef struct A {
    void *f0;
    void *f4;
    u8 f8;
    u8 f9;
    s16 fa;
    u32 fc;
    u32 f10;
} A;

extern T *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern void *Mem_AllocHeap5(u32);
extern void UnitActor_RunDisplacementTask(void);

void UnitActor_QueueDisplacement(void *a, void *b, u8 c, u8 d, s16 e, u32 f, u32 g)
{
    T *t = UnitActor_EnqueueCommand(a, b);
    A *p;
    t->f10 = 6;
    t->f12 = 1;
    t->f11 = UnitActor_GetDirection(b);
    t->f14 = UnitActor_RunDisplacementTask;
    p = t->f18 = Mem_AllocHeap5(0x14);
    p->f4 = b;
    p->f0 = a;
    p->f8 = c;
    p->f9 = d;
    p->f4 = b;
    p->fa = e;
    p->fc = f;
    p->f10 = g;
    t = UnitActor_EnqueueCommand(a, b);
    t->f10 = 7;
    t->f12 = 1;
}
