#include "types.h"

extern s32 func_020e0cf0(s32);
extern void func_020e0ac0(s32, s32, s32, s32);

void func_ov011_0213d3b8(void *self, s32 a) {
    if (func_020e0cf0(0x26) == 4) {
        return;
    }
    func_020e0ac0(0, 0x26, 0x23df, a);
}
