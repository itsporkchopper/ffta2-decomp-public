#include "types.h"
typedef struct Q Q;
typedef struct { u8 p0[8]; Q *q; } S;
struct Q { u8 p0[0x10]; u32 f10; u32 f14; u8 f18[4]; u32 f1c; void (*f20)(Q *, S *); };
extern u32 File_ReadAllocated(u32 a, void *b, S *c, u32 d);
void func_02049120(S *s)
{
    Q *q = s->q;
    q->f14 = File_ReadAllocated(q->f10, q->f18, s, 1);
    if (q->f20) q->f20(q, s);
    q->f1c = 0;
}
