#include "types.h"
extern s32 func_020d0c50(s32);
extern void func_020d0c78(s32, u32);
void func_020f6468(s32 d)
{
    s32 v = func_020d0c50(0xe);
    v += d;
    if (v < 0) {
        v = 0;
    } else if (v > 3) {
        v = 3;
    }
    func_020d0c78(0xe, v & 0xff);
}
