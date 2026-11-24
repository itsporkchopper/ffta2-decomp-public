#include "types.h"

extern void func_0210a828(u32);
extern s32 ItemMenu_GetBuyPrice(u32);
extern void func_0210aac8(s32);

void func_ov011_02140f20(void *a, u32 b) {
    if (b >= 1 && b <= 0x19b) {
        func_0210a828(b);
        func_0210aac8(ItemMenu_GetBuyPrice(b));
    }
}
