#include "types.h"

extern void func_0202532c(u32 h);
extern void func_020219fc(u32 h);
extern void func_020237f0(u32 h);

void func_02027e44(u32 h)
{
    switch ((h >> 28) & 0xf) {
    case 1:
        func_0202532c(h);
        break;
    case 2:
        func_020219fc(h);
        break;
    case 3:
        func_020237f0(h);
        break;
    }
}
