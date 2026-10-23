#include "types.h"
typedef struct { u16 a; u16 b; } T;
extern T *func_020cb3bc(u32 id);
s32 func_021084e8(u16 *x, u16 *y)
{
    u32 a = *x;
    u32 b = *y;
    T *p = func_020cb3bc(a);
    T *q = func_020cb3bc(b);
    if (p == 0 || q == 0) {
        return a - b;
    }
    return p->b - q->b;
}
