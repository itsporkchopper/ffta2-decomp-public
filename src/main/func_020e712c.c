#include "types.h"

typedef struct E { u32 *tab; u32 a; u32 b; u8 n; u8 pad[3]; } E;
typedef struct S { u32 pad[5]; u32 pos; u32 idx; E a[3]; E b[3]; E c[3]; } S;
s32 func_020e712c(S *s)
{
    u32 pos = s->pos;
    E *p = s->a;
    if (p[s->idx].tab[(p[s->idx].n - 1) * 2] > pos) return 0;
    p = s->b;
    if (p[s->idx].tab[(p[s->idx].n - 1) * 2] > pos) return 0;
    p = s->c;
    return p[s->idx].tab[(p[s->idx].n - 1) * 2] <= pos;
}