#include "types.h"
typedef struct { u32 a, b; } E;
typedef struct { E e[5]; u8 pad[0x10]; u32 f38; } Q;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_0203a788(u32 a, u32 b, s32 c, void *d);
extern void func_0203a838(u32 a, u32 b, void *c);
extern void func_0203a9c4(u32 a, s32 b, s32 c);
extern void func_02070224(void);
void BattleCalc_CallFunction(Q *q, s32 n, s32 x, u32 fmt, ...)
{
    char *ap = (char *)((u32)&fmt & ~3) + 4;
    if (n == 2) MI_CpuFill8((u8 *)q + 0x60, 0, 0x20);
    func_0203a788(q->f38, q->e[n].b, 0x100, func_02070224);
    func_0203a838(q->f38, fmt, &ap);
    func_0203a9c4(q->f38, x, 0);
}
