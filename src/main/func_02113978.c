#include "types.h"
extern s32 func_02094160(u32 a);
s32 func_02113978(u32 a)
{
    s32 r = 0;
    s32 x = func_02094160(a & 0xff);
    s32 y = func_02094160(0x7f);
    if (x != 0) {
        if (x == y) r = 1;
    }
    return r;
}
