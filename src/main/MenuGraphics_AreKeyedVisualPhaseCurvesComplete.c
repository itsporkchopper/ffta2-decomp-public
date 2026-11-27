#include "types.h"

typedef struct E { u32 *tab; u32 a; u32 b; u8 n; u8 pad[3]; } E;
typedef struct S { u32 pad[5]; u32 pos; u32 idx; E a[3]; E b[3]; E c[3]; } S;

static inline u32 last(E *p, u32 i)
{
    E *e = &p[i];
    return e->tab[(e->n - 1) * 2];
}

s32 MenuGraphics_AreKeyedVisualPhaseCurvesComplete(S *s)
{
    u32 pos = s->pos;
    if (last(s->a, s->idx) > pos) return 0;
    if (last(s->b, s->idx) > pos) return 0;
    return last(s->c, s->idx) <= pos;
}
