#include "types.h"
typedef struct { u32 a, b; } E;
typedef struct { E e[5]; u8 pad[0x10]; u32 f38; } Q;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void ScriptVm_BindProgram(u32 a, u32 b, s32 c, void *d);
extern void ScriptVm_PushArgumentsV(u32 a, u32 b, void *c);
extern void ScriptVm_CallFunction(u32 a, s32 b, s32 c);
extern void BattleCalc_DispatchNative(void);
void BattleCalc_CallFunction(Q *q, s32 n, s32 x, u32 fmt, ...)
{
    char *ap = (char *)((u32)&fmt & ~3) + 4;
    if (n == 2) MI_CpuFill8((u8 *)q + 0x60, 0, 0x20);
    ScriptVm_BindProgram(q->f38, q->e[n].b, 0x100, BattleCalc_DispatchNative);
    ScriptVm_PushArgumentsV(q->f38, fmt, &ap);
    ScriptVm_CallFunction(q->f38, x, 0);
}
