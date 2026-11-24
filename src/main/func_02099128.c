#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; u8 fc; } CB;
typedef struct { CB *f0; void *f4; } P;
typedef struct { u32 f0; u32 f4; void *f8; } S;

extern S *Task_Create(s32, s32, s32, s32);
extern P *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);

S *func_02099128(s32 n, s32 a, s32 b, CB *cb)
{
    S *s;
    P *p;
    s32 fl;
    s32 m;
    s = Task_Create(2, a, 0, b);
    m = n;
    fl = n < 0 ? 0 : (m = n, 1);
    p = Mem_AllocFromHeap(2, m >= 0 ? m : -m, 2, fl);
    MI_CpuFill8(p, 0, m);
    s->f8 = p;
    p->f4 = s;
    p->f0 = cb;
    if (cb != 0) {
        cb->fc = 0;
        cb->f8 = (u32)p->f4;
    }
    return s;
}
