#include "types.h"

extern s32 func_020e0cf0(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);

void func_ov011_02134c28(void) {
    if (func_020e0cf0(0x41) == 4) {
        return;
    }
    UiTextPanel_Show(1, 0x41, 0x23de, 1);
}
