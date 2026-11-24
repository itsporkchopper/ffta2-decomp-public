#include "types.h"

typedef struct T {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x34];
    u32 f3c;
    u8 pad40[0x24];
    u32 state;
    u32 pad68;
    u32 id;
    u32 prio;
    u32 f74;
    u32 f78;
    u32 f7c;
    u32 f80;
    u32 f84;
    u32 f88;
    u32 f8c;
    u32 f90;
    u32 f94;
    u32 f98;
    u32 f9c;
    u32 fa0;
    u32 fa4[3];
    u32 fb0;
} T;

extern u32 OS_DisableInterrupts(void);
extern u32 func_02006c34(void);
extern void func_02006d7c(T *);
extern void func_0200762c(T *, void *, u8 *);
extern void MIi_CpuClear32(u32, void *, u32);
extern void func_02007624(T *, u32);
extern void func_02007130(void);
extern void OS_RestoreInterrupts(u32);

void func_02007034(T *t, void *fn, u32 arg, u8 *top, u32 size, u32 prio)
{
    u32 s;
    s32 id;

    s = OS_DisableInterrupts();
    id = func_02006c34();
    t->prio = prio;
    t->id = (u32)id;
    t->state = 0;
    t->f74 = 0;
    func_02006d7c(t);
    t->f94 = (u32)top;
    t->f90 = (u32)top - size;
    t->f98 = 0;
    *(u32 *)(t->f94 - 4) = 0xfddb597d;
    *(u32 *)t->f90 = 0x7bf9dd5b;
    t->f9c = t->fa0 = 0;
    func_0200762c(t, fn, (u8 *)((u32)top - 4));
    t->f4 = arg;
    t->f3c = (u32)func_02007130;
    MIi_CpuClear32(0, (void *)((u32)top - size + 4), size - 8);
    t->f84 = 0;
    t->f88 = 0;
    t->f8c = 0;
    func_02007624(t, 0);
    t->f78 = 0;
    t->f80 = 0;
    t->f7c = 0;
    MIi_CpuClear32(0, &t->fa4, 0xc);
    t->fb0 = 0;
    OS_RestoreInterrupts(s);
}
