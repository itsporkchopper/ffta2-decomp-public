#include "ui_object.h"

typedef struct {
    UiObj base;
    u8 p1[0x27];
    u8 requestLifecycleState;
    s32 fa4;
    u32 fa8_0 : 4;
    s32 closeImmediately : 1;
    u32 openingStatePollingEnabled : 1;
    u32 fa8_6 : 1;
    u32 fa8_r : 25;
} UiChoiceRequestWindowView;

extern void UiObj_HideTree(UiChoiceRequestWindowView *treeCursor);
extern void Obj_RequestCloseIfNeeded(s32 windowId);
extern void UiWindow_FinalizeChoiceRequest(UiChoiceRequestWindowView *requestWindow);

void UiWindow_BeginChoiceRequestClose(UiChoiceRequestWindowView *requestWindow)
{
    if (requestWindow == 0) {
        return;
    }
    UiObj_HideTree(requestWindow);
    if (requestWindow->closeImmediately) {
        Obj_RequestCloseIfNeeded(*(s32 *)((u8 *)requestWindow + 0x100));
        UiWindow_FinalizeChoiceRequest(requestWindow);
        requestWindow->closeImmediately = 0;
    }
    requestWindow->openingStatePollingEnabled = 0;
    requestWindow->requestLifecycleState = 3;
}
