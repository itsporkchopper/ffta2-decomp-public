#include "menu_widget_kinds.h"

extern u8 gMenuWidgetCompositeChoiceKindTwoResultCodes[];
extern u8 gMenuWidgetCompositeChoiceKindThreeResultCodes[];
extern u8 gMenuWidgetCompositeChoiceKindFourResultCodes[];
extern u8 gMenuWidgetCompositeChoiceKindFiveResultCodes[];
extern u8 gMenuWidgetCompositeChoiceKindSevenResultCodes[];
extern BOOL UiWindow_IsRequestComplete(u8 *requestAddress);
extern void UiWindow_DestroyRequest(void *);
extern void MenuWidget_SetCompositeListElementsVisible(u32);
extern void MenuWidget_HideContentElements(MenuWidgetContentLists *);
extern void MenuWidget_SetContentCloseSoundEnabled(MenuWidgetContentLists *, u32);

void MenuWidget_ProcessCompositeChoiceResult(MenuWidgetCompositeMenu *window)
{
    u32 checkDelayedFollowup = 0;
    u32 resultCode;
    if (window->choiceWindow == 0) {
        return;
    }
    if (UiWindow_IsRequestComplete(window->choiceWindow) == 0) {
        return;
    }
    UiWindow_DestroyRequest(window->choiceWindow);
    window->choiceWindow = 0;
    MenuWidget_SetCompositeListElementsVisible(1);
    if (window->choiceResult == -1) {
        window->resultCode = 0;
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
        resultCode = gMenuWidgetCompositeChoiceKindTwoResultCodes[window->choiceResult];
        break;
    case 3:
        resultCode = gMenuWidgetCompositeChoiceKindThreeResultCodes[window->choiceResult];
        break;
    case 4:
        checkDelayedFollowup = 1;
        resultCode = gMenuWidgetCompositeChoiceKindFourResultCodes[window->choiceResult];
        break;
    case 5:
        resultCode = gMenuWidgetCompositeChoiceKindFiveResultCodes[window->choiceResult];
        break;
    case 7:
        checkDelayedFollowup = 1;
        resultCode = gMenuWidgetCompositeChoiceKindSevenResultCodes[window->choiceResult];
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
        MenuWidget_SetContentCloseSoundEnabled(window->contentLists, 0);
    }
    window->resultCode = resultCode;
}
