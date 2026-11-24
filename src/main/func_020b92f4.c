#include "types.h"

extern u32 Unit_GetDataProperty(void *p, u32 n);
extern u32 Rand_NextU32(u32 n);

u16 func_020b92f4(void *p)
{
    u32 a;
    u32 b;

    switch (Unit_GetDataProperty(p, 0x7f) & 0xff) {
    case 0:
    default:
        a = 0x44;
        b = 0xc6;
        break;
    case 1:
        a = 0x119;
        b = 0x95;
        break;
    case 2:
        a = 0x1bd;
        b = 0xcc;
        break;
    }
    return a + Rand_NextU32(0) % b;
}
