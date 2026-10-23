#include "types.h"

s32 func_020b8978(s32 a)
{
    s32 v = a * 10;
    if (v < 0) {
        v = 0;
    } else if (v > 999) {
        v = 999;
    }
    return v;
}
