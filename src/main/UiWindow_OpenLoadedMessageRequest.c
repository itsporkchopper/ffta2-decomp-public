#include "ui_object.h"

typedef struct {
    UiObj base;
    u8 p1[0x2c];
    u32 fa8;
    void *borrowedTextAddress;
    u32 fb0;
    u16 messageId;
} LoadedMessageRequestView;

extern void UiWindow_StartLoadedMessageRequest(LoadedMessageRequestView *requestWindow);
extern s32 UiObj_ShowTree(void *treeCursor);

s32 UiWindow_OpenLoadedMessageRequest(LoadedMessageRequestView *requestWindow)
{
    u32 w;
    if (requestWindow->borrowedTextAddress == 0 && requestWindow->messageId == 0xffff) {
        return 0xffff;
    }
    if (((s32)(requestWindow->fa8 << 23) >> 31) == 0) {
        requestWindow->fa8 |= 0x80;
    } else {
        UiWindow_StartLoadedMessageRequest(requestWindow);
    }
    if (requestWindow != 0) {
        requestWindow->base.dispatchSuppressed = 0;
    }
    return UiObj_ShowTree(requestWindow);
}
