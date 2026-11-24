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
    u16 f8;
    u8 fa;
    u8 fb;
} A;

extern T *func_02064358(void *, void *);
extern u8 func_02064d9c(void *);
extern void *Mem_AllocHeap5(u32);
extern void *UnitActor_GetUnit(void *);
extern u16 func_0205ea6c(void *, u32);
extern void func_0205ae9c(void *);

void func_0205afd8(void *a, void *b, u8 c, u8 d)
{
    T *t = func_02064358(a, b);
    A *p;
    t->f10 = 6;
    t->f12 = 1;
    t->f11 = func_02064d9c(b);
    t->f14 = func_0205ae9c;
    p = t->f18 = Mem_AllocHeap5(0xc);
    p->f0 = a;
    p->f4 = b;
    p->f8 = func_0205ea6c(UnitActor_GetUnit(b), 0);
    p->fa = c;
    p->fb = d;
    t = func_02064358(a, b);
    t->f10 = 7;
    t->f12 = 1;
}
