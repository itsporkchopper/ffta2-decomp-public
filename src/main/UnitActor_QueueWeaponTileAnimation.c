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

extern T *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern void *Mem_AllocHeap5(u32);
extern void *UnitActor_GetUnit(void *);
extern u16 Unit_GetNthWeapon(void *, u32);
extern void UnitActor_RunWeaponTileAnimationTask(void *);

void UnitActor_QueueWeaponTileAnimation(void *a, void *b, u8 c, u8 d)
{
    T *t = UnitActor_EnqueueCommand(a, b);
    A *p;
    t->f10 = 6;
    t->f12 = 1;
    t->f11 = UnitActor_GetDirection(b);
    t->f14 = UnitActor_RunWeaponTileAnimationTask;
    p = t->f18 = Mem_AllocHeap5(0xc);
    p->f0 = a;
    p->f4 = b;
    p->f8 = Unit_GetNthWeapon(UnitActor_GetUnit(b), 0);
    p->fa = c;
    p->fb = d;
    t = UnitActor_EnqueueCommand(a, b);
    t->f10 = 7;
    t->f12 = 1;
}
