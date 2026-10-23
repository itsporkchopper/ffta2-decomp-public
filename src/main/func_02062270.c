#include "types.h"
extern u32 func_020b4e18(u32 o, u32 m);
extern s32 func_02048f1c(u32 v);
extern u32 func_020b6140(u32 o, s32 k);
static inline BOOL has(u32 o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
u32 func_02062270(u32 o)
{
    s32 r;
    if (!has(o, 0x20)) {
        r = func_02048f1c(func_020b4e18(o, 0x27));
        if (r != 0) return r;
    }
    if (has(o, 1)) return (u16)func_020b6140(o, 0x56);
    return (u16)func_020b6140(o, 0x54);
}
