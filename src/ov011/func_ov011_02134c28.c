#include "types.h"

extern s32 func_020e0cf0(s32);
extern void func_020e0ac0(s32, s32, s32, s32);

void func_ov011_02134c28(void) {
    if (func_020e0cf0(0x41) == 4) {
        return;
    }
    func_020e0ac0(1, 0x41, 0x23de, 1);
}
