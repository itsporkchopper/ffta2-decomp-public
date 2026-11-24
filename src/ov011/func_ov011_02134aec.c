#include "types.h"

extern s32 func_020e0cf0(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);

void func_ov011_02134aec(void) {
    if (func_020e0cf0(0x20) == 4) {
        return;
    }
    UiTextPanel_Show(0, 0x20, 0x233b, 0);
}
