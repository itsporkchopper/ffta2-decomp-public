#include "types.h"
extern u32 Unit_GetProperty(u32 o, u32 m);
s32 func_020bb4e0(u32 *a, u32 *b) {
    u32 y = *b;
    u32 x = Unit_GetProperty(*a, 7);
    return x - Unit_GetProperty(y, 7);
}
