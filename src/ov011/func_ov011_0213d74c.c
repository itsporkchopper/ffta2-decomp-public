#include "types.h"

extern s32 func_020b99cc(s32, s32, s32);
extern s32 func_ov011_0213d448(s32 *, s32 *);

s32 func_ov011_0213d74c(s32 *a, s32 *b) {
    s32 x = *b;
    s32 q = func_020b99cc(*a, 0, 0x75);
    s32 d = func_020b99cc(x, 0, 0x75) - q;
    if (d != 0) {
        return d;
    }
    return func_ov011_0213d448(a, b);
}
