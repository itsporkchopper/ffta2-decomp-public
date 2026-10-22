#include "types.h"

extern s32 func_020e0cf0(s32);
extern void func_020e0ac0(s32, s32, s32, s32);

void func_ov011_02134bbc(void) {
    if (func_020e0cf0(0x25) == 4) {
        return;
    }
    func_020e0ac0(1, 0x25, 0x23d7, 0);
}
