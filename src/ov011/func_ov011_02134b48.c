#include "types.h"

extern s32 func_020e0cf0(s32);
extern void func_020e0efc(s32, s32, s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void func_020e0c78(s32, s32);

void func_ov011_02134b48(s32 a, s32 b) {
    if (func_020e0cf0(0x24) == 4) {
        return;
    }
    if (b == 0) {
        func_020e0efc(2, 0, 0xad);
        UiTextPanel_Show(0, 0x24, 0x23de, 1);
    } else {
        UiTextPanel_Show(1, 0x24, 0x23d6, 0);
    }
    func_020e0c78(0x24, 0);
}
