#include "types.h"
extern u32 func_020b4e18(u32 o, u32 m);
extern s32 func_020b6140(u32 o, u32 k);
static inline BOOL has(u32 o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
static inline BOOL zero6(u32 o) {
    return func_020b4e18(o, 6) == 0;
}
BOOL func_0209b99c(u32 o)
{
    s32 a, b;
    if (zero6(o)) return 0;
    a = 0;
    b = a;
    if (!(has(o, 1) ? 1 : a)) {
        if (!has(o, 4)) b = 1;
    }
    if (b) {
        if (!has(o, 0x20)) a = 1;
    }
    if (!a) {
        if (has(o, 1)) return 0;
    }
    if (has(o, 4)) {
        if (func_020b4e18(o, 4) >= 9) return 0;
        if (func_020b4e18(o, 4) == 0) return 0;
    }
    return func_020b6140(o, 0xb5) != 0;
}
