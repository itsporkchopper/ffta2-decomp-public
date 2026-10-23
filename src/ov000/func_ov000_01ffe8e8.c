#include "types.h"

typedef struct { s32 x, y, z; } V3;
extern void func_02002e24(V3 *);

void func_ov000_01ffe8e8(V3 *p)
{
    V3 t;
    s32 a;
    s32 b;
    s32 c;
    a = p->x;
    c = p->z;
    b = p->y;
    t.x = a;
    t.y = b;
    t.z = c;
    func_02002e24(&t);
}
