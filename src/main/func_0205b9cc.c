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
    s32 f4;
} A;

extern T *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern A *Mem_AllocHeap5(u32);
extern void func_0205b74c(void);
extern void func_0205b848(void);

void func_0205b9cc(void *a, void *b, s32 c, s32 d)
{
    T *t = UnitActor_EnqueueCommand(a, b);
    A *p;
    t->f10 = 6;
    t->f12 = 1;
    t->f11 = UnitActor_GetDirection(b);
    t->f14 = d ? (void *)func_0205b74c : (void *)func_0205b848;
    p = t->f18 = Mem_AllocHeap5(8);
    p->f0 = b;
    p->f4 = c;
    t = UnitActor_EnqueueCommand(a, b);
    t->f10 = 7;
    t->f12 = 1;
}
