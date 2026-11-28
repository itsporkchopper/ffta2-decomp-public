#include "types.h"

typedef struct {
    u8 pad[0x80];
    u32 f80_0 : 1;
    u32 f80_1 : 1;
    u32 f80_2 : 1;
    u32 f80_3 : 1;
    u32 f80_4 : 1;
    s32 inputDisabled : 1;
    u8 pad2[0x1e8 - 0x84];
    void *listWidget;
} ItemSelectListInputDispatchPrefixView;

extern s32 Pad_GetPressed(void);
extern s32 Pad_GetRepeat(void);
extern s32 Pad_GetHeld(void);
extern s32 Touch_GetFlags(void);
extern void UiList_HandleInput(void *listWidget, s32 pressedButtons, s32 repeatedButtons, s32 heldButtons, s32 touchFlags);

void ItemSelect_ProcessListInput(ItemSelectListInputDispatchPrefixView *listPanel)
{
    void *listWidget;
    s32 pressedButtons, repeatedButtons, heldButtons;

    if (listPanel == 0 || (listWidget = listPanel->listWidget) == 0) return;
    if (listPanel->inputDisabled) return;
    pressedButtons = Pad_GetPressed();
    repeatedButtons = Pad_GetRepeat();
    heldButtons = Pad_GetHeld();
    UiList_HandleInput(listWidget, pressedButtons, repeatedButtons, heldButtons, Touch_GetFlags());
}
