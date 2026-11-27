#include "types.h"

typedef struct {
    u8 pad0[0x85];
    u8 f85;
    u8 pad86[0xd1 - 0x86];
    u8 choiceKind;
    s16 choiceResult;
    u16 choiceDelayCounter;
    u8 padd6[0xec - 0xd6];
    void *contentLists;
    u8 pad0f0[0xf8 - 0xf0];
    void *choiceWindow;
} MenuWidgetCompositeChoiceAccess;

extern u8 data_ov007_02142788[];
extern u8 data_ov007_0214278c[];
extern u8 data_ov007_02142790[];
extern u8 data_ov007_02142794[];
extern u8 data_ov007_02142798[];
extern u32 UiWindow_IsRequestComplete(void);
extern void UiWindow_DestroyRequest(void *);
extern void MenuWidget_SetCompositeListElementsVisible(u32);
extern void MenuWidget_HideContentElements(void *);
extern void func_ov007_0213bce0(void *, u32);

void MenuWidget_ProcessCompositeChoiceResult(MenuWidgetCompositeChoiceAccess *window)
{
    u32 checkDelayedFollowup = 0;
    u32 resultCode;
    if (window->choiceWindow == 0) {
        return;
    }
    if (UiWindow_IsRequestComplete() == 0) {
        return;
    }
    UiWindow_DestroyRequest(window->choiceWindow);
    window->choiceWindow = 0;
    MenuWidget_SetCompositeListElementsVisible(1);
    if (window->choiceResult == -1) {
        window->f85 = 0;
        return;
    }
    resultCode = 0;
    switch (window->choiceKind) {
    case 0:
    case 1:
        resultCode = 2;
        break;
    case 2:
        checkDelayedFollowup = 1;
        resultCode = data_ov007_02142788[window->choiceResult];
        break;
    case 3:
        resultCode = data_ov007_0214278c[window->choiceResult];
        break;
    case 4:
        checkDelayedFollowup = 1;
        resultCode = data_ov007_02142790[window->choiceResult];
        break;
    case 5:
        resultCode = data_ov007_02142794[window->choiceResult];
        break;
    case 7:
        checkDelayedFollowup = 1;
        resultCode = data_ov007_02142798[window->choiceResult];
        break;
    case 15:
        break;
    case 13:
        resultCode = 5;
        break;
    }
    if (checkDelayedFollowup != 0) {
        if (resultCode == 5) {
            window->choiceKind = 13;
            window->choiceDelayCounter = 10;
            MenuWidget_HideContentElements(window->contentLists);
            return;
        }
        checkDelayedFollowup = 0;
    }
    if (checkDelayedFollowup == 0 && resultCode != 0) {
        func_ov007_0213bce0(window->contentLists, 0);
    }
    window->f85 = resultCode;
}
