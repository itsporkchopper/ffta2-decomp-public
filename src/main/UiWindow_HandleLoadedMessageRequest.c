#include "pad.h"

typedef struct {
    u8 p0[0x7c];
    u32 requestOwnerAddress;
    u8 requestKind;
    u8 p1[0x22];
    u8 requestPhase;
    s32 fa4;
    u32 fa8_0 : 1;
    s32 advanceRequested : 1;
    u32 fa8_2 : 3;
    s32 openingStatePollingEnabled : 1;
    u32 fa8_6 : 1;
    s32 openPending : 1;
    s32 resourcesReady : 1;
    u32 fa8_r : 23;
    u32 borrowedTextAddress;
    u32 borrowedTextMessageGroup;
    u16 messageId;
    u16 advanceButtonMask;
    u16 advanceInputDelayTicks;
    u16 advanceInputElapsedTicks;
    u8 faceTextureLoadParameters[8];
    u8 messageWindowPlacementPrefix[8];
    s32 faceTextureEnabled;
    u8 pd0[12];
    s32 messageWindowId;
    s32 resourceLoadRequest;
} O;

typedef struct {
    u8 messageWindowParameters[0x18];
    u32 borrowedTextAddress;
    u32 borrowedTextMessageGroup;
    u16 messageId;
    u16 advanceButtonMask;
    u16 advanceInputDelayTicks;
    u8 p1[2];
    void *faceTextureLoadParametersAddress;
    u32 requestOwnerAddress;
} D;

typedef struct {
    u32 cmd;
    D *initialization;
} M;

typedef struct {
    u8 resourceKind;
    u8 allocationHeapId;
    u8 pad[2];
    void *faceTextureLoadParametersAddress;
} R;

extern void UiWindow_ResetRequestState(O *requestWindow);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern s32 ResourceLoad_Start(R *descriptorAddress, s32 descriptorCount, O *receiver);
extern void UiWindow_SetLoadedRequestBorrowedText(O *requestWindow, u32 borrowedTextAddress, u32 borrowedTextMessageGroup);
extern void UiWindow_SetLoadedRequestMessageId(O *requestWindow, u16 messageId);
extern void UiWindow_StartLoadedMessageRequest(O *requestWindow);
extern s32 Obj_GetStateById(s32 windowId);
extern void UiWindow_BeginLoadedMessageRequestClose(O *requestWindow);
extern void UiWindow_FinalizeLoadedMessageRequest(O *requestWindow);
extern void Obj_RequestCloseIfNeeded(s32 windowId);
extern void Obj_RequestCloseById(s32 windowId);
extern void Obj_DestroyById(s32 *objectIdAddress);
extern s32 UiWindow_IsRequestReadyToAdvance(O *requestAddress);

extern void UiSequence_RequestAdvance(O *requestAddress);

s32 UiWindow_HandleLoadedMessageRequest(O *request, M *message)
{
    R loadDescriptor;
    D *initialization;
    s32 messageWindowState;
    switch (message->cmd) {
    case 1:
        initialization = message->initialization;
        UiWindow_ResetRequestState(request);
        request->borrowedTextAddress = 0;
        request->messageId = 0xffff;
        MI_CpuCopy8(initialization, request->messageWindowPlacementPrefix, 0x18);
        request->messageWindowId = -1;
        request->requestKind = 0x83;
        request->requestOwnerAddress = initialization->requestOwnerAddress;
        request->advanceButtonMask = initialization->advanceButtonMask;
        request->advanceInputDelayTicks = initialization->advanceInputDelayTicks;
        request->advanceInputElapsedTicks = 0;
        request->fa8_6 = 1;
        if (request->faceTextureEnabled != 0) {
            MI_CpuCopy8(initialization->faceTextureLoadParametersAddress, request->faceTextureLoadParameters, 8);
            loadDescriptor.resourceKind = 5;
            loadDescriptor.allocationHeapId = 0xff;
            loadDescriptor.faceTextureLoadParametersAddress = request->faceTextureLoadParameters;
            request->resourceLoadRequest = ResourceLoad_Start(&loadDescriptor, 1, request);
        } else {
            request->resourceLoadRequest = 0;
            request->resourcesReady = 1;
        }
        if (initialization->borrowedTextAddress != 0) {
            UiWindow_SetLoadedRequestBorrowedText(request, initialization->borrowedTextAddress, initialization->borrowedTextMessageGroup);
        } else {
            UiWindow_SetLoadedRequestMessageId(request, initialization->messageId);
        }
        break;
    case 7:
        request->resourcesReady = 1;
        break;
    case 5:
        request->openingStatePollingEnabled = 1;
        break;
    case 8:
        if (request->openPending) {
            if (!request->resourcesReady) {
                break;
            }
            UiWindow_StartLoadedMessageRequest(request);
            request->openPending = 0;
        }
        switch (request->requestPhase) {
        case 1:
            if (request->openingStatePollingEnabled) {
                messageWindowState = Obj_GetStateById(request->messageWindowId);
                if (messageWindowState != 2 && messageWindowState != 3) {
                    goto e1;
                }
                request->requestPhase = 2;
            e1:;
            }
            break;
        case 2:
            if (request->advanceInputElapsedTicks < request->advanceInputDelayTicks) {
                request->advanceInputElapsedTicks++;
            }
            if (request->advanceRequested) {
                UiWindow_BeginLoadedMessageRequestClose(request);
            }
            break;
        case 3:
            if (request->messageWindowId != -1) {
                messageWindowState = Obj_GetStateById(request->messageWindowId);
                if (messageWindowState != 5 && messageWindowState != 6) {
                    goto e2;
                }
                UiWindow_FinalizeLoadedMessageRequest(request);
            e2:;
            }
            break;
        }
        break;
    case 12:
        if (request->advanceButtonMask != 0) {
            if (UiWindow_IsRequestReadyToAdvance(request) != 0) {
                if (request->advanceInputElapsedTicks >= request->advanceInputDelayTicks) {
                    if (request->advanceButtonMask & Pad_GetPressed()) {
                        UiSequence_RequestAdvance(request);
                    }
                }
            }
        }
        break;
    case 6:
        Obj_RequestCloseIfNeeded(request->messageWindowId);
        break;
    case 2:
        if (request->messageWindowId != -1) {
            Obj_RequestCloseById(request->messageWindowId);
            Obj_DestroyById(&request->messageWindowId);
            request->messageWindowId = -1;
        }
        break;
    }
    return 0;
}
