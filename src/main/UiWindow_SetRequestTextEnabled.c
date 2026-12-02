#include "types.h"

typedef struct UiRequestWindowFlagsView { u8 pad[0xa8]; u32 pad2 : 9; s32 textSuppressed : 1; } UiRequestWindowFlagsView;

extern s32 UiWindow_GetRequestObjectId(UiRequestWindowFlagsView *requestWindow);
extern void Obj_SetTextSuppressedById(s32 objectId, u32 suppressed);

void UiWindow_SetRequestTextEnabled(UiRequestWindowFlagsView *requestWindow, s32 textEnabled)
{
    u32 suppressed;
    s32 requestObjectId;
    if (requestWindow == 0) return;
    suppressed = textEnabled == 0;
    if (requestWindow->textSuppressed == suppressed) return;
    requestWindow->textSuppressed = suppressed;
    requestObjectId = UiWindow_GetRequestObjectId(requestWindow);
    if (requestObjectId == -1) return;
    Obj_SetTextSuppressedById(requestObjectId, suppressed);
}
