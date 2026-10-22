#include "types.h"

void func_0201b4d0(u32 **p)
{
    if (((void *volatile *)p)[0] == 0) {
        return;
    }
    *p[0] = 0;
    p[0] = 0;
}
