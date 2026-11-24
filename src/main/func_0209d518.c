#include "types.h"
extern s32 func_020944dc(s32);
extern u32 Unit_ResolveSelector(u32);
extern s32 func_02094494(u32, s32);
#pragma opt_propagation off
s32 func_0209d518(u32 *o, u8 *p)
{
    s32 r4 = 0;
    s32 f;
    f = p[3] != 0;
    if (p[2] == 0xff) {
        func_020944dc(f);
    } else {
        r4 = func_02094494(Unit_ResolveSelector(p[2]), f);
        if (r4 == 0) return 0x10;
        if (p[3] == 2) return 0x10;
    }
    o[2] = r4;
    return 0x1c;
}
