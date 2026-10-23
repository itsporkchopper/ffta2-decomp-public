#include "types.h"

typedef struct {
    u8 p0[0xa];
    u16 fa;
} A;

extern u8 *func_020ba190(A *a);
extern void func_020b8c0c(A *a);

u8 *func_020ba9f8(A *a, u8 b, u8 c, u8 d)
{
    u8 *t;

    if (a == 0) return 0;
    a->fa |= 8;
    t = func_020ba190(a);
    t[8] = b;
    t[9] = c;
    t[0xa] = d;
    func_020b8c0c(a);
    return t;
}
