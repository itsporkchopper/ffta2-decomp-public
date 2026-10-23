#include "types.h"
extern s32 func_0206de14(s32);
extern const u8 data_0211a188[];
s32 func_0206de38(s32 a, u32 b, s32 c)
{
    s32 i;
    if (a < 0 || a >= 4) return 0;
    if (b >= 4) return 0;
    i = func_0206de14(a);
    for (;;) {
        if (i < 0) i = 3;
        if ((u32)i >= 4) i = 0;
        if (data_0211a188[i] == b) return a;
        i += c;
        a += c;
    }
}
