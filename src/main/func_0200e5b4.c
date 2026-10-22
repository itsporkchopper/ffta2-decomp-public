#include "types.h"

extern u32 func_0200e398(u32, u16 *);

void func_0200e5b4(u32 *p, u32 *q)
{
    u16 v;
    if (func_0200e398(0, &v) != 0) {
        return;
    }
    if (p != 0) {
        *p = (v & 8) != 0;
    }
    if (q != 0) {
        *q = (v & 4) != 0;
    }
}
