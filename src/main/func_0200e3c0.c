#include "types.h"

extern u32 func_0200e2cc(u32, u32, u32);

u32 func_0200e3c0(u32 a, u32 b, u32 c)
{
    u32 v;
    switch (a) {
    case 1:
        v = 1;
        break;
    case 3:
        v = 2;
        break;
    case 2:
        v = 3;
        break;
    default:
        v = 0;
        break;
    }
    if (v == 0) {
        return 0xffff;
    }
    return func_0200e2cc(v, b, c);
}
