#include "ui_object.h"

typedef struct {
    UiObj base;
    u8 p1[0x27];
    u8 requestLifecycleState;
    s32 fa4;
    u32 fa8_0 : 4;
    s32 fa8_4 : 1;
    u32 fa8_5 : 1;
    u32 fa8_6 : 1;
    s32 fa8_7 : 1;
    u32 fa8_r : 24;
    void *fac;
    u32 fb0;
    u16 fb4;
    u8 pb6[2];
    u8 fb8[0xc];
    u8 fc4[0x18];
    s32 messageWindowId;
    void *resourceLoadRequest;
} UiLoadedMessageRequestWindowView;

extern s32 Obj_GetStateById(s32 windowId);
extern void Obj_DestroyById(s32 *objectIdAddress);
extern void ResourceLoad_RequestDestroy(void *loadGroup);

void UiWindow_FinalizeLoadedMessageRequest(UiLoadedMessageRequestWindowView *requestWindow)
{
    if (requestWindow == 0) {
        return;
    }
    if (requestWindow != 0) {
        requestWindow->base.dispatchSuppressed = 1;
    }
    if (Obj_GetStateById(requestWindow->messageWindowId) != 6) {
        Obj_DestroyById(&requestWindow->messageWindowId);
    }
    requestWindow->messageWindowId = -1;
    requestWindow->fa8_6 = 1;
    if (requestWindow->resourceLoadRequest != 0) {
        ResourceLoad_RequestDestroy(requestWindow->resourceLoadRequest);
        requestWindow->resourceLoadRequest = 0;
    }
    requestWindow->requestLifecycleState = 0x80;
}
