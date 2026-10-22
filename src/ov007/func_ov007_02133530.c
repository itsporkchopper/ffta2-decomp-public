#include "types.h"

extern u32 func_ov007_021331d4(u32 a);
extern u32 func_ov007_02133480(u32 a, u32 id, s32 flag);
extern u32 _fmul(u32 a, u32 b);
extern u32 func_0201951c(u32 a);

u32 func_ov007_02133530(u32 a, u32 id)
{
    u32 t;
    if (a == 0) {
        return 0;
    }
    if (id >= 0x200) {
        return 0;
    }
    t = func_ov007_021331d4(a);
    return func_0201951c(_fmul(t, func_ov007_02133480(a, id, 1)));
}
