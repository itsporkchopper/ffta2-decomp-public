#include "types.h"

extern void func_02025a98(u32 h, u32 b);
extern void func_02021bfc(u32 h, u32 b);

void Efx_SetHandleDrawingSuppressed(u32 h, u32 b)
{
    switch ((h >> 28) & 0xf) {
    case 1:
        func_02025a98(h, b);
        break;
    case 2:
        func_02021bfc(h, b);
        break;
    }
}
