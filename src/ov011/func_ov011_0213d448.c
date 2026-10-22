#include "types.h"

extern s32 func_020b4e18(s32, s32);

s32 func_ov011_0213d448(s32 *a, s32 *b) {
    s32 y = *b;
    s32 x = func_020b4e18(*a, 7);
    return x - func_020b4e18(y, 7);
}
