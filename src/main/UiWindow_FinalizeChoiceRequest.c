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
    u32 fa8_r : 25;
    u8 p2[0x48];
    s32 fh[1];
} UiChoiceRequestWindowView;

extern s32 Obj_GetStateById(s32 windowId);
extern void Obj_DestroyById(s32 *objectIdInOut);

void UiWindow_FinalizeChoiceRequest(UiChoiceRequestWindowView *requestWindow)
{
    if (requestWindow == 0) {
        return;
    }
    if (requestWindow != 0) {
        requestWindow->base.dispatchSuppressed = 1;
    }
    if (Obj_GetStateById(*(s32 *)((u8 *)requestWindow + 0x100)) != 6) {
        Obj_DestroyById((s32 *)((u8 *)requestWindow + 0x100));
    }
    *(s32 *)((u8 *)requestWindow + 0x100) = -1;
    requestWindow->fa8_6 = 1;
    requestWindow->requestLifecycleState = 0x80;
}
