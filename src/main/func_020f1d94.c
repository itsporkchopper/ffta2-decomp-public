#include "types.h"
typedef struct { u16 a; u16 b; } E;
extern E *func_020cb3bc(u32 id);
s32 func_020f1d94(u16 *x, u16 *y)
{
    u32 b;
    u32 a;
    s32 r;
    a = *x;
    b = *y;
    r = 0;
    if (a >= 1 && a <= 0x19b) {
        E *p = func_020cb3bc(a);
        E *q = func_020cb3bc(b);
        r = p->b - q->b;
    }
    if (r == 0) r = a - b;
    return r;
}
