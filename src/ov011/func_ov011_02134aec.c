#include "types.h"

extern s32 UiTextPanel_GetStateById(s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);

void func_ov011_02134aec(void) {
    if (UiTextPanel_GetStateById(0x20) == 4) {
        return;
    }
    UiTextPanel_Show(0, 0x20, 0x233b, 0);
}
