#include "types.h"

extern s32 func_020b4e18(s32, s32);
extern s32 func_ov011_0213d448(s32 *, s32 *);

s32 func_ov011_0213d4fc(s32 *a, s32 *b) {
    s32 x = *b;
    s32 y = *a;
    s32 d = func_020b4e18(x, 0x20) - func_020b4e18(y, 0x20);
    if (d != 0) {
        return d;
    }
    return func_ov011_0213d448(a, b);
}
