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
    u16 f0;
    u16 f2;
    s32 f4;
    s32 f8;
    void *fc;
} A;

extern T *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern A *Mem_AllocHeap5(u32);
extern void UnitActor_RunPositionMoveTask(void);

void UnitActor_QueuePositionMove(void *a, void *b, u16 c, u16 d, s32 e, u8 f)
{
    T *t = UnitActor_EnqueueCommand(a, b);
    A *p;
    float v;
    t->f10 = 6;
    t->f12 = 1;
    t->f11 = UnitActor_GetDirection(b);
    t->f14 = UnitActor_RunPositionMoveTask;
    p = t->f18 = Mem_AllocHeap5(0x10);
    p->fc = b;
    p->f0 = c;
    p->f2 = d;
    if (1.0f / (float)e > 0) {
        v = 0.5f + 4096.0f * (1.0f / (float)e);
    } else {
        v = 4096.0f * (1.0f / (float)e) - 0.5f;
    }
    p->f4 = (s32)v;
    p->f8 = f;
    t = UnitActor_EnqueueCommand(a, b);
    t->f10 = 7;
    t->f12 = 1;
}
