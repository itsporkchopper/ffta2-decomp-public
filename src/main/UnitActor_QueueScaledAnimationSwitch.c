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
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
} A;

extern T *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern A *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, s32, s32);
extern void UnitActor_RunShrinkingAnimationSwitchTask(void);
extern void UnitActor_RunStretchingAnimationSwitchTask(void);

void UnitActor_QueueScaledAnimationSwitch(void *a, void *b, s32 c, s32 d)
{
    A *p;
    T *t = UnitActor_EnqueueCommand(a, b);
    t->f10 = 6;
    t->f12 = 1;
    t->f11 = UnitActor_GetDirection(b);
    t->f14 = c ? (void *)UnitActor_RunShrinkingAnimationSwitchTask : (void *)UnitActor_RunStretchingAnimationSwitchTask;
    p = t->f18 = Mem_AllocHeap5(0x20);
    MI_CpuFill8(p, 0, 0x20);
    p->f4 = b;
    p->f0 = a;
    p->f10 = 0;
    p->f14 = c;
    p->fc = 0;
    p->f8 = d;
    t = UnitActor_EnqueueCommand(a, b);
    t->f10 = 7;
    t->f12 = 1;
}
