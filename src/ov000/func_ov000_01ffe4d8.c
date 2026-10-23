#include "types.h"

typedef struct { s32 x, y, z, w; } V4;
extern void func_02002e84(V4 *, V4 *);

void func_ov000_01ffe4d8(V4 *p)
{
    struct { s32 x, y, z; } t;
    s32 a, b, c;
    a = p->x;
    c = p->z;
    b = p->y;
    t.x = a;
    t.y = b;
    t.z = c;
    func_02002e84((V4 *)&t, (V4 *)&t);
    p->x = t.x;
    p->y = t.y;
    p->z = t.z;
    p->w = 0;
}
