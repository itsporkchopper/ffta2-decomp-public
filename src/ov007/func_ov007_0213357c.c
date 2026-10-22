#include "types.h"

extern u32 func_ov007_02133530(u32 a, u32 id);
extern u32 func_020195a4(u32 a);
extern u32 _fdiv(u32 a, u32 b);
extern u8 *func_020cb288(u32 id);
extern u16 func_ov007_0213300c(u8 *a, u8 *b);

u32 func_ov007_0213357c(u32 a, u32 id)
{
    u32 r;
    u8 *p;
    u16 t;
    if (a == 0) {
        return 0;
    }
    if (id >= 0x200) {
        return 0;
    }
    r = func_020195a4(func_ov007_02133530(a, id));
    p = func_020cb288(id);
    if (p == 0) {
        return 0;
    }
    t = func_ov007_0213300c(p, 0);
    if (t != 0) {
        r = _fdiv(r, func_020195a4(t));
    }
    return r;
}
