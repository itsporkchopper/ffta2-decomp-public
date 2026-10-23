#include "types.h"
extern u32 func_020b4e18(u32 o, u32 m);
extern u32 func_020b5980(u32 o, u32 k);
static inline BOOL has(u32 o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
BOOL func_020bb24c(u32 o) {
    s32 a = 0;
    s32 b = 0;
    if (!has(o, 1)) {
        if (!has(o, 4)) b = 1;
    }
    if (b != 0) {
        if (!has(o, 0x20)) a = 1;
    }
    if (a != 0) {
        if (func_020b5980(o, 1) != 0) return 1;
    }
    return 0;
}
