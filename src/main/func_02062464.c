#include "types.h"
extern u32 func_020b4e18(u32 o, u32 m);
extern s32 func_020635d0(u32 o, s32 k);
extern s32 func_020623ec(u32 o);
static inline BOOL has(u32 o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
s32 func_02062464(u32 o)
{
    if (has(o, 0x20)) return 1;
    if (func_020635d0(o, 9) != 0 || func_020635d0(o, 0x18) != 0) {
        return func_020623ec(o);
    }
    return 0x13;
}
