#include "types.h"

extern s32 func_020bc620(s32 a, s32 b);

s32 func_020b82a0(s32 a, s32 b)
{
    s32 r = func_020bc620(b, a);
    if (r >= 0) {
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
