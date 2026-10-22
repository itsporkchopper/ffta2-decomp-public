#include "types.h"

void func_0201b504(u8 **p, u32 v)
{
    if (((void *volatile *)p)[0] != 0) {
        p[0][0x40] = v;
    }
}
