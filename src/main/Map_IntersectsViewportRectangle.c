#include "types.h"
typedef struct { s16 a, b, c, d; } R;
BOOL Map_IntersectsViewportRectangle(R *p, R *q)
{
    s32 w = p->a - p->c;
    s32 h = p->b - p->d;
    if (q->c <= w) return 0;
    if (q->d <= h) return 0;
    if (q->a >= w + 0x100) return 0;
    return q->b < h + 0xc0;
}
