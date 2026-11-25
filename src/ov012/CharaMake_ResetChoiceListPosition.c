#include "types.h"

extern void func_020b3be0(u32, s32, s32, s32);

void CharaMake_ResetChoiceListPosition(u8 *self) {
    u8 *p = *(u8 **)(self + 0x10);
    if (p == 0) return;
    func_020b3be0(*(u32 *)(p + 0x7c), 0, 0, 0);
}
