#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u32 f0, f4, f8, fc, f10, f14, f18, f1c; } E;
extern E data_0212e4e8[];
extern s32 func_02020000();
extern void func_0201ffe8();
s32 func_02084a08(void)
{
    s32 r = 1;
    s32 i = 0;
    goto cond;
body:
    {
        E *e = &data_0212e4e8[i];
        if (e->f8 != 0) {
            if (func_02020000(e->f8) != 0) {
                func_0201ffe8(e->f8);
                e->f8 = 0;
            } else {
                r = 0;
            }
        }
        if (e->f14 != 0) {
            if (func_02020000(e->f14) != 0) {
                func_0201ffe8(e->f14);
                e->f14 = 0;
            } else {
                r = 0;
            }
        }
    }
    i++;
cond:
    if (i < 0x2f) goto body;
    return r;
}
