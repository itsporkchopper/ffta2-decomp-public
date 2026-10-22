#include "types.h"

extern void func_0201b118(u32 h);
extern void func_0201b12c(u32 h);

void func_0201b1d0(u32 h, u32 flags)
{
    if (flags & 1) {
        func_0201b118(h);
    }
    if (flags & 2) {
        func_0201b12c(h);
    }
}
