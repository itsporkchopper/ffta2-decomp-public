#include "types.h"

typedef struct SharedMessageWindowView {
    u8 pad0[0x98];
    s32 f98_0 : 1;
    s32 f98_1 : 1;
    s32 f98_2 : 1;
    s32 f98_3 : 1;
    s32 f98_4 : 1;
    s32 f98_5 : 1;
    s32 f98_6 : 1;
    s32 cleared : 1;
    s32 f9c;
} SharedMessageWindowView;

extern void UiObj_SetVisible(SharedMessageWindowView *object, s32 visibilityValue);
extern void UiObj_HideTree(SharedMessageWindowView *treeCursor);
extern void UiWindow_ClearFaceAndText(SharedMessageWindowView *window);

void UiWindow_HideAndOptionallyClearSharedMessageWindow(SharedMessageWindowView *window, s32 clearContents)
{
    if (window == 0) return;
    if (window->cleared != 0) return;
    window->f9c = 0;
    if (clearContents != 0) {
        UiObj_SetVisible(window, 0);
        UiObj_HideTree(window);
        UiWindow_ClearFaceAndText(window);
        window->cleared = 1;
        return;
    }
    UiObj_HideTree(window);
}
