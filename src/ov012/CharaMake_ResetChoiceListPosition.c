#include "types.h"

extern void UiList_SetScrollAndSelection(u32, s32, s32, s32);

void CharaMake_ResetChoiceListPosition(u8 *self) {
    u8 *choiceWindow = *(u8 **)(self + 0x10);
    if (choiceWindow == 0) return;
    UiList_SetScrollAndSelection(*(u32 *)(choiceWindow + 0x7c), 0, 0, 0);
}
