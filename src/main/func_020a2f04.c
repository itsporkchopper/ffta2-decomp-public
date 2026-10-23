#include "types.h"
extern s32 func_020a2d98(u32);
extern void func_020a18a4(s32, s32 *);
void func_020a2f04(s32 *o, u32 k) {
    s32 r = func_020a2d98(k);
    if (o[0] == -1) {
        return;
    }
    func_020a18a4(r, o);
    o[0] = -1;
}
