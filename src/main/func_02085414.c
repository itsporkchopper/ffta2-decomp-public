#include "types.h"

extern s32 func_02085318();
extern s32 func_0204a954(s32);
extern s32 func_0204a968(s32, s32);

u8 func_02085414(u8 *p)
{
    u32 i = 0;
    u32 sum = 0;
    if (p == 0) {
        return 0;
    }
    goto cond;
body:
    sum += func_02085318(p + i, 0);
    if (func_0204a954(p[i]) != 0) {
        i++;
    }
    i++;
cond:
    if (p[i] != 0 && func_0204a968(p[i], 0) == 0 && func_0204a968(p[i], 1) == 0) goto body;
    return sum;
}
