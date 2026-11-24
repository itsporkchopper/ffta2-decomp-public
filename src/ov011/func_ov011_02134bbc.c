#include "types.h"

extern s32 func_020e0cf0(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);

void func_ov011_02134bbc(void) {
    if (func_020e0cf0(0x25) == 4) {
        return;
    }
    UiTextPanel_Show(1, 0x25, 0x23d7, 0);
}
