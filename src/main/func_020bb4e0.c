#include "types.h"
extern u32 func_020b4e18(u32 o, u32 m);
s32 func_020bb4e0(u32 *a, u32 *b) {
    u32 y = *b;
    u32 x = func_020b4e18(*a, 7);
    return x - func_020b4e18(y, 7);
}
