#include "wireless_session.h"
#include "ui_object.h"

WirelessUiState *gWirelessUi;
s8 gWirelessSessionDone;
s8 gWirelessResult;
s8 gWirelessHandshakeCancelPollDisabled;
s8 gWirelessHandshakeStarted;
WirelessPacket *gWirelessHandshakeChildData;
WirelessPacket *gWirelessHandshakeParentData;

extern char gWirelessResourceName[];
extern u8 gWirelessHelpLayoutName[];
extern u32 gUiWindowSharedHelpLayoutResource;

extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, s32 resourceArg, s32 layoutId, u8 *parentObject);
extern void UiObj_SetRect(u8 *object, s32 x, s32 y, s32 width, s32 height);
extern void UiObj_ShowTree(u8 *treeCursor);
extern s32 UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiImage_SetTextureRectIndex(s32 imageElement, s32 textureRectIndex);
extern s32 Stub_ReturnZero(u8 *a, s32 b);
extern void *Mem_AllocFromHeap(u32 heapId, s32 byteCount, u32 unusedParameter, u32 fromFront);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiDsl_InitLoadDescriptor(void *descriptor);
extern s32 UiDsl_SubmitLoadDescriptor(void *descriptor);
extern u32 UiLayout_Load(void *resourceName, s32 allocationMode);
extern s32 UiResource_AreLoadsComplete(void);
extern void UiTextPanel_AcquireGroup(void);
extern void *UiObj_Create(void *storage, u32 size, u32 handlerAddress, void *message);
extern void UiObj_SetVisible(void *object, u8 visibility);
extern void UiObj_RequestDestroy(void *object);
extern s32 UiObj_TestRegistryAbsence(u32 targetAddress);
extern void UiTextPanel_ReleaseGroup(void);
extern void UiResource_FreeLoadedData(u32 resourceData);
extern void Mem_Free(void *ptr);
extern void SoftReset_SetInhibit(s32 n);
extern void System_NoOpBeforeNameEntryOrWirelessUi(void);
extern u32 Rand_NextU32(s32 a);
extern void *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId);
extern void Task_Kill(void *task);
extern void EventScript_NoOpNameEntryCompletionCallback(void);
extern void SoftReset_ClearInhibit(s32 n);
extern void Wireless_RunSessionTask(WirelessTask *self);

s32 Wireless_HandleUiMessage(u8 *self, s32 *msg)
{
    switch (*msg) {
    case 1:
    {
        UiLayoutHeader *layoutHeader;
        s32 resourceId = gWirelessUi->resourceId;
        if (self == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&((UiObj *)self)->elementStorage, resourceId, 0, self);
        }
        UiObj_SetRect(self, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        UiObj_ShowTree(self);
        break;
    }
    case 8:
        UiImage_SetTextureRectIndex(UiElement_FindById(&((UiObj *)self)->elementStorage, 0), (u8)gWirelessUi->linkLevel);
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

void Wireless_InitUi(WirelessTask *self)
{
    struct { u32 a; u32 b; u8 c, d, e, f; } loadDescriptor;
    gWirelessUi = Mem_AllocFromHeap(5, 0xc, 3, 1);
    MI_CpuFill8(gWirelessUi, 0, 0xc);
    gWirelessResult = 0;
    UiDsl_InitLoadDescriptor(&loadDescriptor);
    loadDescriptor.b = (u32)gWirelessResourceName;
    loadDescriptor.c = 2;
    loadDescriptor.d = 3;
    loadDescriptor.e = 2;
    gWirelessUi->resourceId = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
    if (gUiWindowSharedHelpLayoutResource == 0) {
        gUiWindowSharedHelpLayoutResource = UiLayout_Load(gWirelessHelpLayoutName, 2);
    }
    for (;;) {
        if (UiResource_AreLoadsComplete() != 0) break;
        self->cb(1);
    }
    UiTextPanel_AcquireGroup();
    gWirelessUi->object = UiObj_Create(0, 0x7c, (u32)Wireless_HandleUiMessage, 0);
    UiObj_SetVisible(gWirelessUi->object, 0);
}

void Wireless_DestroyUi(WirelessTask *self)
{
    if (gWirelessUi->object != 0) {
        u32 uiObjectAddress;
        UiObj_RequestDestroy(gWirelessUi->object);
        uiObjectAddress = (u32)gWirelessUi->object;
        for (;;) {
            if (UiObj_TestRegistryAbsence(uiObjectAddress) != 0) break;
            self->cb(1);
        }
        gWirelessUi->object = 0;
    }
    UiTextPanel_ReleaseGroup();
    UiResource_FreeLoadedData(gWirelessUi->resourceId);
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    Mem_Free(gWirelessUi);
    gWirelessUi = 0;
}

s32 Wireless_Main(WirelessTask *self)
{
    s8 *selectionPointer;
    void *sessionTask;
    s32 result;
    s32 selection;

    SoftReset_SetInhibit(1);
    System_NoOpBeforeNameEntryOrWirelessUi();
    Wireless_InitUi(self);
    selectionPointer = &gWirelessSessionStartOrExitSelectionStorage;
    result = -1;
    for (;;) {
        selection = *selectionPointer;
        if (selection != 0) break;
        Rand_NextU32(0);
        self->cb(1);
    }
    switch (selection) {
    case 1:
        gWirelessSessionDone = 0;
        sessionTask = Task_Create(6, (u32)Wireless_RunSessionTask, 0x4000, self->taskId);
        for (;;) {
            if (gWirelessSessionDone != 0) break;
            self->cb(1);
        }
        Task_Kill(sessionTask);
        switch (gWirelessResult) {
        case 0: break;
        case 1: result = 1; break;
        case 2: result = 2; break;
        case 3: result = -2; break;
        case 5: result = -4; break;
        case 4: result = -6; break;
        case 6: result = -5; break;
        case 7: result = -3; break;
        }
        break;
    case 2:
        result = 2;
        break;
    }
    Wireless_DestroyUi(self);
    EventScript_NoOpNameEntryCompletionCallback();
    SoftReset_ClearInhibit(1);
    return result;
}

// linker-alias: gWirelessHelpLayoutName gWirelessResourceName 0xc .data
char gWirelessResourceName[20] =
    "Wireless\0\0\0\0"
    "help";
