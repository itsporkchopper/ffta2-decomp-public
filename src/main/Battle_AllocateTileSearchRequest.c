#include "types.h"
typedef struct { s32 f0; s32 f4; s32 f8; s32 fc; u8 a; u8 b; u8 c; u8 d; u8 e[4]; s32 f18; s32 f1c; } S;
extern S *Mem_AllocHeap6OrHeap5Tail(s32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
S *Battle_AllocateTileSearchRequest(s32 a, s32 b)
{
    S *s = Mem_AllocHeap6OrHeap5Tail((a * b - 1) * 6 + 0x28);
    s->c = 0;
    s->d = 0;
    s->f0 = 0;
    s->f4 = 0;
    s->fc = 0;
    s->f8 = 0;
    s->a = a;
    s->b = b;
    s->f18 = 0;
    s->f1c = 0;
    MI_CpuFill8(s->e, 0, 4);
    return s;
}
