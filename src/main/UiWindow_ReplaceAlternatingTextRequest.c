#include "types.h"

typedef struct { u8 pad[0x7c]; u16 messageId; u8 activeRequestIndex; u8 p3; u8 *textRequests[1]; } AlternatingTextRequestHostView;
typedef struct { u32 pad[7]; AlternatingTextRequestHostView *alternatingTextRequestHost; } AlternatingTextRequestHostRegistryPrefixView;
typedef struct { s32 transitionMode; s32 f4; s32 b0 : 1; } AlternatingTextRequestReplaceParameters;
typedef struct { u8 pad[8]; s32 f8; u32 pad2[3]; u32 pad3 : 2; u32 f20_2 : 1; u32 rest : 29; s32 fc; } X;
typedef struct { u8 pad[8]; u32 transitionMode; u32 frameStyle; u8 pad2[0x10]; u32 pad3 : 2; u32 b2 : 1; u32 rest : 29; } UiTextRequestDescriptorView;
extern AlternatingTextRequestHostRegistryPrefixView gUiWindows;
extern void UiSequence_TryAdvanceWindowRequest(void *);
extern s32 UiWindow_CanReopenTextRequest(void *);
extern u8 *UiWindow_GetTextRequestDescriptor(void *);
extern void UiWindow_ReplaceTextRequestMessage(void *, u32);
extern void UiWindow_OpenRequest(void *);
extern void *UiWindow_GetRequestObjectId(void *);
extern void Obj_SetWindowFrameColorPreset(void *, s32);

void UiWindow_ReplaceAlternatingTextRequest(u32 messageId, AlternatingTextRequestReplaceParameters *textRequestParameters)
{
    s32 requestedTransitionMode;
    s32 transitionMode;
    s32 t;
    void *textRequest;
    AlternatingTextRequestHostView *requestHost;
    UiTextRequestDescriptorView *requestDescriptor;
    requestHost = gUiWindows.alternatingTextRequestHost;
    t = 0;
    if (requestHost == 0) return;
    requestHost->messageId = messageId;
    requestedTransitionMode = 0;
    if (textRequestParameters != 0) {
        requestedTransitionMode = textRequestParameters->transitionMode;
        if (requestedTransitionMode >= 2) requestedTransitionMode = 0;
    }
    if (textRequestParameters != 0) {
        if (textRequestParameters->f4 == 1) t = 1;
    }
    switch (requestedTransitionMode) {
    case 0:
        transitionMode = 0;
        break;
    case 1:
        transitionMode = 1;
        break;
    default:
        transitionMode = 0;
        break;
    }
    if (requestHost->activeRequestIndex != 0xff) {
        u32 *previousTextRequest = (u32 *)requestHost->textRequests[requestHost->activeRequestIndex];
        previousTextRequest[0xa8 / 4] |= 0x10;
        UiSequence_TryAdvanceWindowRequest(previousTextRequest);
    }
    requestHost->activeRequestIndex = (requestHost->activeRequestIndex == 0);
    textRequest = requestHost->textRequests[requestHost->activeRequestIndex];
    if (UiWindow_CanReopenTextRequest(textRequest) == 0) {
        UiSequence_TryAdvanceWindowRequest(textRequest);
        requestHost->activeRequestIndex = 0xff;
        return;
    }
    requestDescriptor = (UiTextRequestDescriptorView *)UiWindow_GetTextRequestDescriptor(textRequest);
    requestDescriptor->transitionMode = transitionMode;
    requestDescriptor->b2 = t;
    requestDescriptor->frameStyle = (textRequestParameters->b0 != 0) ? 0 : 2;
    UiWindow_ReplaceTextRequestMessage(textRequest, messageId);
    UiWindow_OpenRequest(textRequest);
    if (textRequestParameters->b0 == 0) {
        Obj_SetWindowFrameColorPreset(UiWindow_GetRequestObjectId(textRequest), 0);
    }
}
