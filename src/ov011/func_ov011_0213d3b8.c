#include "types.h"

extern s32 func_020e0cf0(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);

void func_ov011_0213d3b8(void *self, s32 a) {
    if (func_020e0cf0(0x26) == 4) {
        return;
    }
    UiTextPanel_Show(0, 0x26, 0x23df, a);
}
