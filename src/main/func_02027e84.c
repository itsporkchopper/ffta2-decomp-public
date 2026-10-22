#include "types.h"

extern void func_02025a38(u32 h, u32 b);
extern void func_02021bb0(u32 h, u32 b);

void func_02027e84(u32 h, u32 b)
{
    switch ((h >> 28) & 0xf) {
    case 1:
        func_02025a38(h, b);
        break;
    case 2:
        func_02021bb0(h, b);
        break;
    }
}
