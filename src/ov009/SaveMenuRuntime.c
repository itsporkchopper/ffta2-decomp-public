#include "pad.h"
#include "ui_object.h"
#include "save_data.h"
#include "ui_list.h"
typedef struct {
    u8 unknown[0xc];
    void (*yieldCallback)(s32);
} SaveMenuTaskContext;

void *gSaveMenu;
u8 *gSaveMenuSlotIoBuffer;
u8 *gSaveMenuRewriteSourceBuffer;
u16 gSaveMenuBackupLockId;
/* No code reaches the byte after the scene id; it keeps its config symbol. */
u8 gSaveMenuReturnSceneIdUnreferencedStorage;
s8 gSaveMenuReturnSceneId;

extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetMessage(void *textElement, u32 messageId, u32 unused);
extern s32 SaveMenu_GetMode(void);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void SndPlayer_FadeVolume(void *player, s32 fadeDuration, s32 volume);
extern void Obj_ShowMessageAndWaitForClose(SaveMenuTaskContext *taskContext, u32 messageId, u32 yPlacementOperand, u32 backgroundQuadEnabled, s32 initialDelayTicks, u32 titleSelector, u32 textControllerAdvanceFlags);
extern void Obj_CloseAndDestroy(SaveMenuTaskContext *taskContext, u32 *windowIdInOut, s32 skipCloseRequest);
extern void SaveMenu_ShowTerminalMessage(SaveMenuTaskContext *taskContext, u32 messageId);
extern s32 SaveMenu_ReadDirectoryBlocks(SaveMenuTaskContext *taskContext, void *directoryBlocksOut, void *backupLockIdAddress);
extern BOOL SaveMenu_ValidateDirectoryBlock(void *directoryBlock, s32 *validationErrorOut);
extern SaveMainBlock *SaveData_GetMainBlock(void);
extern void Text_SetPrimaryArgument(s32 value);
extern s32 SaveMenu_ReadAndDecodeMainPayload(SaveMenuTaskContext *taskContext, s32 payloadIndex, void *decodedPayloadOut, void *backupLockIdAddress);
extern s32 SaveMenu_WriteDirectoryBlock(SaveMenuTaskContext *taskContext, void *directoryBlock, s32 directoryIndex, void *backupLockIdAddress);
extern s32 SaveMenu_WriteEncodedMainPayload(SaveMenuTaskContext *taskContext, s32 payloadIndex, void *encodedPayload, void *backupLockIdAddress);
extern void SaveMenu_SetRememberedSlotIndex(s32 slotIndex);
extern void SaveMenu_SetOperationStatus(s32 status);

u32 SaveMenu_OpenMessageWindow(SaveMenuTaskContext *taskContext, u32 messageId, s16 yPlacementOperand);

typedef struct {
    u32 summaryPresent;
    u32 unitCount;
    u32 flaggedEntryCount;
    u8 textBytes[20];
    u16 h20;
    u8 pad22;
    u8 growthStage;
    u16 playTimeHours;
    u8 playTimeMinutes;
    u8 playTimeSeconds;
} SaveSlotSummaryAccess;

typedef struct {
    u8 pad0[0x1c];
    u32 rowDisplayEnabled;
    u32 selectedSlotIndex;
    u8 pad24[0x1ec - 0x24];
    SaveSlotSummaryAccess cachedSlotSummaries[1];
} SaveMenuRowAccess;

extern void UiElement_SetVisibleWithChildren(void *element, u32 visible);
extern void UiNumber_SetValue(void *element, u32 flags, u32 value);
extern void UiText_SetString(void *textElement, void *text, u32 z);
extern s32 Text_GetEncodedGlyphLimit(void);

u32 SaveMenu_UpdateSlotRow(u32 itemDrawCallbackContext, void *rowElements, u32 cellContext, u32 slotIndex)
{
    SaveMenuRowAccess *menu;
    UiElement *element;
    u8 *textBytes;
    UiElement *textElement;
    SaveSlotSummaryAccess *summary;
    s32 i;

    element = UiElement_FindById(rowElements, 0x5c);

    UiElement_SetVisibleWithChildren(element, 0);
    menu = gSaveMenu;
    if (menu->rowDisplayEnabled == 0) {
        return 1;
    }
    summary = &menu->cachedSlotSummaries[slotIndex];
    if (summary->summaryPresent == 0) {
        if (menu->selectedSlotIndex != slotIndex) {
            element = UiElement_FindById(rowElements, 0x2c);
            UiElement_SetVisibleWithChildren(element, 1);
            element = UiElement_FindById(rowElements, 0x38);
            UiElement_SetVisibleWithChildren(element, 0);
        } else {
            element = UiElement_FindById(rowElements, 0x2c);
            UiElement_SetVisibleWithChildren(element, 0);
            element = UiElement_FindById(rowElements, 0x38);
            UiElement_SetVisibleWithChildren(element, 1);
        }
        element = UiElement_FindById(rowElements, 0);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x16);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x44);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x46);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x49);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x4d);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x50);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x53);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x56);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x78);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x5a);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        element = UiElement_FindById(rowElements, 0x5b);
        UiText_SetMessage(element, 0xcb8c, 0);
        element->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        element = UiElement_FindById(rowElements, 0x7a);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        element = UiElement_FindById(rowElements, 0x7b);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
    } else {
        if (menu->selectedSlotIndex != slotIndex) {
            element = UiElement_FindById(rowElements, 0);
            UiElement_SetVisibleWithChildren(element, 1);
            element = UiElement_FindById(rowElements, 0x16);
            UiElement_SetVisibleWithChildren(element, 0);
        } else {
            element = UiElement_FindById(rowElements, 0);
            UiElement_SetVisibleWithChildren(element, 0);
            element = UiElement_FindById(rowElements, 0x16);
            UiElement_SetVisibleWithChildren(element, 1);
        }
        element = UiElement_FindById(rowElements, 0x2c);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x38);
        UiElement_SetVisibleWithChildren(element, 0);
        element = UiElement_FindById(rowElements, 0x44);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x46);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x49);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x4d);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x50);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x53);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x56);
        UiElement_SetVisibleWithChildren(element, 1);
        element = UiElement_FindById(rowElements, 0x78);
        if (summary->h20 & 0x8000) {
            UiElement_SetVisibleWithChildren(element, 1);
        } else {
            UiElement_SetVisibleWithChildren(element, 0);
        }
        element = UiElement_FindById(rowElements, 0x5a);
        element->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x49), 0, summary->playTimeHours);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x4d), 0, summary->playTimeMinutes);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x50), 0, summary->playTimeSeconds);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x53), 0, summary->unitCount);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x56), 0, summary->flaggedEntryCount);
        textElement = UiElement_FindById(rowElements, 0x5a);
        i = 0;
        textBytes = summary->textBytes;
        goto cond;
    body:
        if (textBytes[i] >= Text_GetEncodedGlyphLimit()) {
            textBytes[i] = 2;
        }
        i++;
    cond:
        if (i < 20) goto body;
        summary->textBytes[19] = 0;
        UiText_SetString(textElement, summary->textBytes, 0);
        UiNumber_SetValue(UiElement_FindById(rowElements, 0x46), 0, summary->growthStage);
        element = UiElement_FindById(rowElements, 0x5b);
        element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        element = UiElement_FindById(rowElements, 0x7a);
        if ((summary->h20 & 0xff) == 0) {
            element->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        } else {
            element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        }
        element = UiElement_FindById(rowElements, 0x7b);
        if ((summary->h20 & 0xff) == 1) {
            element->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        } else {
            element->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
        }
    }
    UiNumber_SetValue(UiElement_FindById(rowElements, 0x44), 0, slotIndex + 1);
    return 1;
}


extern void UiImage_SetColorIndices(UiElement *image, u32 firstColorIndex, u32 secondColorIndex, u32 cornerColorMode);

void SaveMenu_SetLeadingImageColorIndices(UiCallbackElement *imageElement)
{
    UiElementStorage *imageTable;
    s32 imageIndex;
    s32 base;

    base = imageElement->header.descriptor->elementIndex + 1;
    imageTable = imageElement->header.storage;

    imageIndex = base;
    goto cond;
body:
    {
        UiElement *imageEntry = imageTable->elements[imageIndex];
        if (imageEntry->kind == 2) {
            if (imageIndex == base) {
                UiImage_SetColorIndices(imageEntry, 0x33, 0x34, 1);
            } else if (imageIndex == base + 1) {
                UiImage_SetColorIndices(imageEntry, 0x34, 0x35, 1);
            }
        }
    }
    imageIndex++;
cond:
    if (imageIndex < base + imageElement->associatedRecordSpan) goto body;
}


typedef struct SaveMenuWindowObjectAccess {
    UiObj base;
    UiList *listWidget;
    u8 hitRectStorage[4];
} SaveMenuWindowObjectAccess;

typedef struct {
    u32 layoutHandle;
} SaveMenuLayoutAccess;

extern void *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, void *parentObject);
extern void UiList_InitHitRects(void *list, void *hitRects, u32 elementId, u32 skipHitRectPopulation);
extern void UiList_SetItemDrawCallback(void *list, void *drawCallback);
extern void UiObj_ShowTree(void *treeCursor);
extern void UiTextPanel_SetGroupOffset(u32 i, u32 b, u32 c);
extern void UiTextPanel_Show(u32 groupSelector, u32 panelId, u32 messageId, u32 verticalSlotIndex);
extern void HitRects_Register(void *p);
extern void HitRects_Unregister(void *p);
extern void UiTextPanel_HideById(u32 panelId);
extern void UiElements_ClearTextUploadMarks(void *elementStorage);

u32 SaveMenu_HandleWindowMessage(SaveMenuWindowObjectAccess *windowObject, u32 *message)
{
    u32 layoutHandle;
    UiElement *headerTextElement;
    u32 headerMessageId;

    switch (*message) {
    case 1:
        layoutHandle = ((SaveMenuLayoutAccess *)gSaveMenu)->layoutHandle;
        if (windowObject != 0) {
            UiElements_BuildFromLayout(&windowObject->base.elementStorage, layoutHandle, 0, windowObject);
        }
        windowObject->listWidget = ((UiChildListElement *)UiElement_FindById(&windowObject->base.elementStorage, 0x10))->childList;
        UiList_InitHitRects(windowObject->listWidget, windowObject->hitRectStorage, 0x38, 0);
        headerTextElement = UiElement_FindById(&windowObject->base.elementStorage, 0xe);
        switch (SaveMenu_GetMode()) {
        case 0:
        case 3:
            headerMessageId = 0xcb8d;
            SaveMenu_SetLeadingImageColorIndices(UiElement_FindById(&windowObject->base.elementStorage, 0));
            break;
        case 1:
        case 2:
            headerMessageId = 0xcb8e;
            break;
        }
        UiText_SetMessage(headerTextElement, (u16)headerMessageId, 0);
        UiList_SetItemDrawCallback(windowObject->listWidget, SaveMenu_UpdateSlotRow);
        UiObj_ShowTree(windowObject);
        UiTextPanel_SetGroupOffset(2, 0, 0xad);
        UiTextPanel_Show(0, 1, 0x23de, 0);
        break;
    case 5:
        HitRects_Register(windowObject->hitRectStorage);
        break;
    case 4:
        HitRects_Unregister(windowObject->hitRectStorage);
        UiTextPanel_HideById(1);
        break;
    case 8:
        if (windowObject->listWidget != 0 && windowObject->listWidget->renderObject != 0) {
            UiElements_ClearTextUploadMarks(&windowObject->listWidget->renderObject->elementStorage);
        }
        break;
    }
    return 0;
}

typedef struct { u32 resourceBatchAddress; void *resourceName; u8 allocationMode; u8 firstTexturePreloadSelector; u8 secondTexturePreloadSelector; u8 thirdTexturePreloadSelector; } UiLoadDescriptor;
typedef struct { u16 sceneId; u16 submode; } PreviousSceneState;

typedef struct {
    u32 layoutHandle;
    u32 windowObject;
    u32 uiUpdateTaskAddress;
    u32 uiDrawTaskAddress;
    u32 deferredSourceFreeTaskAddress;
    u32 frameSubmissionTaskAddress;
    u8 pad18[0x30 - 0x18];
    void *audioHandle;
} SaveMenuLifecycleAccess;

extern char gSaveMenuWinSys1TextureName[];
extern char gSaveMenuWinMiskTextureName[];
extern char gSaveMenuComFigureTextureName[];
extern char gSaveMenuWinTitleTextureName[];
extern char gSaveMenuComSignalTextureName[];
extern char gSaveMenuDataLayoutName[];
extern char gSaveMenuHelpLayoutName[];
extern u32 gUiWindowSharedHelpLayoutResource;

extern void SoftReset_SetInhibit(s32 inhibitBitIndex);
extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32 chunkByteCount);
extern void *Mem_AllocFromHeap(s32 heapId, s32 byteCount, s32 unusedParameter, s32 fromFront);
extern PreviousSceneState *Scene_GetPreviousState(void);
extern void SaveMenu_SetMode(s32 mode);
extern void Graphics_ConfigureDisplayLayout(s32 layoutMode);
extern void GraphicsHeap_Init(s32 heapMode);
extern void MenuGraphics_ResetSubDisplay(void);
extern void Scene_InitializeUiResources(s32 uiResourceMode);
extern u32 Task_Create(s32 heapId, void *taskCallback, s32 stackByteCount, s32 taskId);
extern void Scene_UpdateUiTask(void);
extern void Scene_DrawUiTask(void);
extern void GraphicsTransferQueue_FreeDeferredSourcesTask(void);
extern void Graphics_SubmitFrameCommandsTask(void);
extern u32 UiTexture_GetOrLoad(s32 resourceBatchAddress, void *textureName, s32 graphicsHeapSelector, s32 reservedPixelByteCount);
extern void UiDsl_InitLoadDescriptor(void *descriptor);
extern u32 UiDsl_SubmitLoadDescriptor(void *descriptor);
extern u32 UiLayout_Load(void *resourceName, s32 allocationMode);
extern s32 UiResource_AreLoadsComplete(void);
extern void *EventAudio_LoadMidi(s32 midiEntryId);
extern s32 SndPlayer_FinishArchiveLoad(void *player);
extern void UiTextPanel_AcquireGroup(void);
extern void *UiObj_Create(s32 existingObjectAddress, s32 byteCount, void *messageHandler, s32 creationArgumentsAddress);
extern void FileEntry_SetBackupActivityMarker(s32 markerValue);
extern s32 SaveMenu_ProbeBackupCapacity(void *backupLockIdOut);
extern u32 CARD_GetBackupTotalSize(void);

u32 SaveMenu_Initialize(SaveMenuTaskContext *taskContext)
{
    PreviousSceneState previousSceneState;
    UiLoadDescriptor loadDescriptor;
    s32 yieldDelay;
    s32 backupProbeResult;

    SoftReset_SetInhibit(1);
    yieldDelay = 1;
    for (;;) {
        if (FileEntry_AreAllDone()) break;
        taskContext->yieldCallback(yieldDelay);
    }
    FileEntry_SetReadChunkSize(0x40000);
    gSaveMenuSlotIoBuffer = Mem_AllocFromHeap(6, 0x3408, 3, 1);
    gSaveMenuRewriteSourceBuffer = Mem_AllocFromHeap(6, 0x3408, 3, 1);
    gSaveMenu = Mem_AllocFromHeap(6, 0x264, 3, 1);
    MI_CpuFill8(gSaveMenu, 0, 0x264);
    gSaveMenuReturnSceneId = 9;
    previousSceneState = *Scene_GetPreviousState();
    if (previousSceneState.sceneId == 2 || previousSceneState.sceneId == 10) {
        SaveMenu_SetMode(2);
        gSaveMenuReturnSceneId = 9;
    }
    if (previousSceneState.sceneId == 4) {
        gSaveMenuReturnSceneId = 4;
    }
    Graphics_ConfigureDisplayLayout(4);
    GraphicsHeap_Init(8);
    MenuGraphics_ResetSubDisplay();
    Scene_InitializeUiResources(8);
    ((SaveMenuLifecycleAccess *)gSaveMenu)->uiUpdateTaskAddress = Task_Create(6, Scene_UpdateUiTask, 0, 0xa9);
    ((SaveMenuLifecycleAccess *)gSaveMenu)->uiDrawTaskAddress = Task_Create(6, Scene_DrawUiTask, 0, 0xad);
    ((SaveMenuLifecycleAccess *)gSaveMenu)->deferredSourceFreeTaskAddress = Task_Create(6, GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xb0);
    ((SaveMenuLifecycleAccess *)gSaveMenu)->frameSubmissionTaskAddress = Task_Create(6, Graphics_SubmitFrameCommandsTask, 0, 0xac);
    UiTexture_GetOrLoad(0, gSaveMenuWinSys1TextureName, 2, 0);
    UiTexture_GetOrLoad(0, gSaveMenuWinMiskTextureName, 2, 0);
    UiTexture_GetOrLoad(0, gSaveMenuComFigureTextureName, 2, 0);
    UiTexture_GetOrLoad(0, gSaveMenuWinTitleTextureName, 2, 0);
    UiTexture_GetOrLoad(0, gSaveMenuComSignalTextureName, 2, 0);
    UiDsl_InitLoadDescriptor(&loadDescriptor);
    loadDescriptor.resourceName = gSaveMenuDataLayoutName;
    loadDescriptor.allocationMode = 1;
    loadDescriptor.firstTexturePreloadSelector = 1;
    loadDescriptor.secondTexturePreloadSelector = 3;
    loadDescriptor.thirdTexturePreloadSelector = 2;
    ((SaveMenuLifecycleAccess *)gSaveMenu)->layoutHandle = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gSaveMenuHelpLayoutName, 2);
    yieldDelay = 1;
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        taskContext->yieldCallback(yieldDelay);
    }
    ((SaveMenuLifecycleAccess *)gSaveMenu)->audioHandle = EventAudio_LoadMidi(0x2c);
    yieldDelay = 1;
    for (;;) {
        if (SndPlayer_FinishArchiveLoad(((SaveMenuLifecycleAccess *)gSaveMenu)->audioHandle)) break;
        taskContext->yieldCallback(yieldDelay);
    }
    UiTextPanel_AcquireGroup();
    ((SaveMenuLifecycleAccess *)gSaveMenu)->windowObject = (u32)UiObj_Create(0, 0x1c4, SaveMenu_HandleWindowMessage, 0);
    yieldDelay = 1;
    for (;;) {
        if (FileEntry_AreAllDone()) break;
        taskContext->yieldCallback(yieldDelay);
    }
    FileEntry_SetReadChunkSize(0x800);
    FileEntry_SetBackupActivityMarker(1);
    backupProbeResult = SaveMenu_ProbeBackupCapacity(&gSaveMenuBackupLockId);
    if (backupProbeResult < 0) {
        return 0;
    }
    return CARD_GetBackupTotalSize() >= 0xfe28;
}

extern void Graphics_RequestScreenFadeFromFlags(s32 fadeFlags, s32 fadeDuration, s32 unusedParameter);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern void SndPlayer_UnloadArchive(void *player);
extern void OS_ReleaseLockID(u32 a);
extern void FileEntry_SetBackupActivityMarker(s32 backupActivityMarker);
extern void UiObj_RequestDestroy(void *object);
extern s32 UiObj_TestRegistryAbsence(void *targetAddress);
extern void UiTextPanel_ReleaseGroup(void);
extern s32 SaveMenu_GetOperationStatus(void);
extern void System_ShowAgbCartridgeCompatibilityMessageOnce(void *task, s32 b);
extern void Task_Kill(void *task);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(u32 resourceData);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void Mem_Free(void *ptr);
extern void GraphicsHeap_Shutdown(void);
extern void WorldMap_ResetMenuSelectionsAndResumeStates(void);
extern void SoftReset_ClearInhibit(s32 n);

void SaveMenu_Shutdown(SaveMenuTaskContext *taskContext)
{
    s32 yieldFrames;
    void *registryTarget;

    SndPlayer_FadeVolume(((SaveMenuLifecycleAccess *)gSaveMenu)->audioHandle, 0x1e, 0);
    Graphics_RequestScreenFadeFromFlags(1, 0x1e, 0);
    yieldFrames = 1;
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete()) break;
        taskContext->yieldCallback(yieldFrames);
    }
    SndPlayer_UnloadArchive(((SaveMenuLifecycleAccess *)gSaveMenu)->audioHandle);
    OS_ReleaseLockID(gSaveMenuBackupLockId);
    gSaveMenuBackupLockId = 0;
    FileEntry_SetBackupActivityMarker(0);
    UiObj_RequestDestroy((void *)((SaveMenuLifecycleAccess *)gSaveMenu)->windowObject);
    yieldFrames = 1;
    registryTarget = (void *)((SaveMenuLifecycleAccess *)gSaveMenu)->windowObject;
    for (;;) {
        if (UiObj_TestRegistryAbsence(registryTarget)) break;
        taskContext->yieldCallback(yieldFrames);
    }
    UiTextPanel_ReleaseGroup();
    if (SaveMenu_GetOperationStatus() == 2) {
        System_ShowAgbCartridgeCompatibilityMessageOnce(taskContext, 1);
    }
    yieldFrames = 1;
    registryTarget = 0;
    for (;;) {
        if (UiObj_TestRegistryAbsence(registryTarget)) break;
        taskContext->yieldCallback(yieldFrames);
    }
    Task_Kill((void *)((SaveMenuLifecycleAccess *)gSaveMenu)->uiUpdateTaskAddress);
    Task_Kill((void *)((SaveMenuLifecycleAccess *)gSaveMenu)->uiDrawTaskAddress);
    Task_Kill((void *)((SaveMenuLifecycleAccess *)gSaveMenu)->deferredSourceFreeTaskAddress);
    Task_Kill((void *)((SaveMenuLifecycleAccess *)gSaveMenu)->frameSubmissionTaskAddress);
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(((SaveMenuLifecycleAccess *)gSaveMenu)->layoutHandle);
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    Mem_Free(gSaveMenuSlotIoBuffer);
    Mem_Free(gSaveMenuRewriteSourceBuffer);
    Mem_Free(gSaveMenu);
    GraphicsHeap_Shutdown();
    if (SaveMenu_GetOperationStatus() == 2) {
        WorldMap_ResetMenuSelectionsAndResumeStates();
    }
    SoftReset_ClearInhibit(1);
}

#pragma push
typedef struct {
    u32 summaryPresent;
    u8 pad4[0x24];
} SaveSlotPresenceAccess;

typedef struct {
    u8 pad0[0x80];
    u8 hitRectStorage[4];
} SaveMenuWindowAccess;

typedef struct {
    u8 pad0[4];
    SaveMenuWindowAccess *windowObject;
    u8 pad8[0x20 - 8];
    s32 selectedSlotIndex;
    u8 pad24[0x1ec - 0x24];
    SaveSlotPresenceAccess cachedSlotSummaries[1];
} SaveMenuSelectionAccess;



extern void HitRects_Register(void *a);

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(void *hitRects, u32 x, u32 y, u32 d);
extern s32 HitRects_HasOtherHitAt(void *self, u32 x, u32 y);
extern void Sound_PlayMenuEffect(s32 effectId);
extern s32 UiTextPanel_GetTouchStateById(s32 panelId);
extern void HitRects_Unregister(void *a);

#pragma opt_propagation off
s32 SaveMenu_SelectSlot(SaveMenuTaskContext *taskContext, s32 mode, s32 selectedSlotIndex)
{
    s32 touchConfirmSlot = selectedSlotIndex;
    SaveMenuWindowAccess *windowObject = ((SaveMenuSelectionAccess *)gSaveMenu)->windowObject;
    u32 keys;
    u32 touchFlags;
    s32 hitIndex;
    s32 otherHit;
    u8 touchPosition[2];

    ((SaveMenuSelectionAccess *)gSaveMenu)->selectedSlotIndex = touchConfirmSlot;
    Pad_ClearPressed();
    HitRects_Register(windowObject->hitRectStorage);
    for (;;) {
        keys = Pad_GetPressed();
        touchFlags = Touch_GetFlags();
        if (touchFlags != 0 && Touch_GetPos(&touchPosition[1], &touchPosition[0])) {
            if (touchFlags & 1) {
                hitIndex = HitRects_FindAt(windowObject->hitRectStorage, touchPosition[1], touchPosition[0], 1);
                otherHit = HitRects_HasOtherHitAt(windowObject->hitRectStorage, touchPosition[1], touchPosition[0]);
                if (hitIndex != -1 && otherHit == 0) {
                    selectedSlotIndex = hitIndex;
                }
                if (((SaveMenuSelectionAccess *)gSaveMenu)->selectedSlotIndex != selectedSlotIndex) {
                    touchConfirmSlot = -1;
                    keys = 0;
                    Sound_PlayMenuEffect(8);
                }
            } else if (touchFlags & 2) {
                hitIndex = HitRects_FindAt(windowObject->hitRectStorage, touchPosition[1], touchPosition[0], 1);
                if (UiTextPanel_GetTouchStateById(1) == 3) {
                    keys = 2;
                } else if (hitIndex != -1 && hitIndex != touchConfirmSlot) {
                    selectedSlotIndex = hitIndex;
                    touchConfirmSlot = hitIndex;
                    keys = 0;
                } else if (hitIndex != -1) {
                    keys = 1;
                }
            }
        }
        if (keys & 0x40) {
            selectedSlotIndex--;
            if (selectedSlotIndex < 0) selectedSlotIndex = 1;
            Sound_PlayMenuEffect(8);
        }
        if (keys & 0x80) {
            selectedSlotIndex++;
            if (selectedSlotIndex > 1) selectedSlotIndex = 0;
            Sound_PlayMenuEffect(8);
        }
        ((SaveMenuSelectionAccess *)gSaveMenu)->selectedSlotIndex = selectedSlotIndex;
        if (keys & 1) {
            if (mode == 1) break;
            if (((SaveMenuSelectionAccess *)gSaveMenu)->cachedSlotSummaries[selectedSlotIndex].summaryPresent != 0) {
                Sound_PlayMenuEffect(1);
                break;
            }
            Sound_PlayMenuEffect(0xa);
        }
        if (keys & 2) {
            selectedSlotIndex = -1;
            Sound_PlayMenuEffect(4);
            SaveMenu_SetOperationStatus(3);
            break;
        }
        taskContext->yieldCallback(1);
    }
    HitRects_Unregister(windowObject->hitRectStorage);
    return selectedSlotIndex;
}

#pragma opt_propagation reset
#pragma pop

void SaveMenu_ShowMessageAndWait(SaveMenuTaskContext *taskContext, u32 messageId)
{
    Obj_ShowMessageAndWaitForClose(taskContext, messageId, 0x40, 0, 8, 0, 0);
}

typedef struct {
    u8 pad[0x2c];
    u32 operationInProgress;
} SaveMenuWriteErrorAccess;


void SaveMenu_HandleWriteError(SaveMenuTaskContext *taskContext, u32 *messageWindowIdInOut, s32 unusedPayloadIndex)
{
    Obj_CloseAndDestroy(taskContext, messageWindowIdInOut, 0);
    ((SaveMenuWriteErrorAccess *)gSaveMenu)->operationInProgress = 0;
    SaveMenu_ShowTerminalMessage(taskContext, 0x90a7);
}

typedef struct {
    u32 w[7];
    u16 h1c;
    u16 h1e;
    u32 w20;
} SaveSlotSummaryCopyView;

typedef struct {
    u8 pad0[4];
    u8 payloadRecordPresent;
    u8 availableForWrite;
    s8 saveSlotIndex;
    s8 secondaryPayloadIndex;
    SaveSlotSummaryCopyView slotSummary;
} SaveDirectoryPayloadRecordView;

typedef struct {
    u8 checksumBytes[4];
    u32 directorySequence;
    u8 pad8[2];
    s8 rememberedSlotIndex;
    u8 padB[0x2c - 0xb];
    SaveDirectoryPayloadRecordView payloadRecords[4];
} SaveDirectoryBlockView;

typedef struct {
    u32 summaryPresent;
    SaveSlotSummaryCopyView slotSummary;
} SaveMenuCachedSlotSummaryView;

typedef struct {
    u8 pad0[0x20];
    s32 selectedSlotIndex;
    u8 pad24[0x28 - 0x24 + 4];
    u32 operationInProgress;
    u8 pad30[4];
    SaveDirectoryBlockView directoryBlocks[2];
    SaveMenuCachedSlotSummaryView cachedSlotSummaries[1];
} SaveMenuSlotRuntimePrefixView;


extern s32 SaveMenu_GetRememberedSlotIndex(void);
extern s32 Obj_RunMessagePromptAndCompareChoice(void *, u32, u32, u32, u32, u32);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *directoryBlocks);
extern void SaveMenu_InitializeDirectoryBlock(void *directoryBlock, s32 saveSlotIndex, s32 secondaryPayloadIndex);
extern void SaveMenu_BuildSlotSummary(void *summaryOut, u32 returnSceneId);
extern void SaveData_PausePlayTime(void);
extern void SaveData_ResumePlayTime(void);
extern s32 SaveMenu_FindSlotPayloadIndex(void *directoryBlock, s32 saveSlotIndex);
extern s32 SaveMenu_FindFreePayloadIndex(void *directoryBlock);
extern void SaveMenu_EncodeMainPayload(void *encodedPayloadOut, SaveMainBlock *mainSaveBlock);

u32 SaveMenu_WriteSlot(SaveMenuTaskContext *taskContext)
{
    u32 directoryValidationError;
    u32 progressWindowId;
    s32 selectedSlotIndex;
    s32 latestDirectoryIndex;
    s32 existingPayloadIndex;
    s32 newPayloadIndex;
    s32 rewriteOriginalDirectoryPending;
    SaveDirectoryBlockView *directoryBlock;
    SaveDirectoryPayloadRecordView *newPayloadRecord;
    SaveSlotSummaryCopyView *slotSummary;
    u32 progressMessageId;

    selectedSlotIndex = SaveMenu_GetRememberedSlotIndex();
    for (;;) {
        selectedSlotIndex = SaveMenu_SelectSlot(taskContext, SaveMenu_GetMode(), selectedSlotIndex);
        if (selectedSlotIndex < 0) {
            return 0;
        }
        directoryBlock = ((SaveMenuSlotRuntimePrefixView *)gSaveMenu)->directoryBlocks;
        if (SaveMenu_ReadDirectoryBlocks(taskContext, directoryBlock, &gSaveMenuBackupLockId) == 1) {
            SaveMenu_ShowTerminalMessage(taskContext, 0x90ab);
            return 4;
        }
        rewriteOriginalDirectoryPending = 0;
        latestDirectoryIndex = SaveMenu_GetLatestDirectoryIndex(directoryBlock);
        directoryBlock = &directoryBlock[latestDirectoryIndex];
        if (SaveMenu_ValidateDirectoryBlock(directoryBlock, &directoryValidationError) == 0) {
            SaveMenu_InitializeDirectoryBlock(directoryBlock, selectedSlotIndex, -1);
            newPayloadIndex = 0;
            existingPayloadIndex = -1;
            rewriteOriginalDirectoryPending = 1;
        } else {
            existingPayloadIndex = SaveMenu_FindSlotPayloadIndex(directoryBlock, selectedSlotIndex);
            if (existingPayloadIndex >= 0) {
                Text_SetPrimaryArgument(selectedSlotIndex + 1);
                if (Obj_RunMessagePromptAndCompareChoice(taskContext, 0xcb85, 0x40, 0, 0, 0) != 0) {
                    continue;
                }
                taskContext->yieldCallback(8);
            }
            newPayloadIndex = SaveMenu_FindFreePayloadIndex(directoryBlock);
            if (existingPayloadIndex >= 0) {
                directoryBlock->payloadRecords[existingPayloadIndex].availableForWrite = 1;
            }
            newPayloadRecord = &directoryBlock->payloadRecords[newPayloadIndex];
            newPayloadRecord->payloadRecordPresent = 1;
            newPayloadRecord->availableForWrite = 0;
            newPayloadRecord->saveSlotIndex = selectedSlotIndex;
            newPayloadRecord->secondaryPayloadIndex = -1;
            directoryBlock->directorySequence++;
            directoryBlock->rememberedSlotIndex = selectedSlotIndex;
            if (directoryBlock->directorySequence == 0) {
                directoryBlock->directorySequence = 1;
                rewriteOriginalDirectoryPending = 1;
            }
        }
        ((SaveMenuSlotRuntimePrefixView *)gSaveMenu)->operationInProgress = 1;
        if (existingPayloadIndex < 0) {
            progressMessageId = 0xcb84;
        } else {
            progressMessageId = 0x90a5;
        }
        Text_SetPrimaryArgument(selectedSlotIndex + 1);
        progressWindowId = SaveMenu_OpenMessageWindow(taskContext, progressMessageId, 0x40);
        slotSummary = &directoryBlock->payloadRecords[newPayloadIndex].slotSummary;
        SaveMenu_BuildSlotSummary(slotSummary, 4);
        SaveMenu_EncodeMainPayload(gSaveMenuSlotIoBuffer, SaveData_GetMainBlock());
        SaveData_PausePlayTime();
        if (SaveMenu_WriteEncodedMainPayload(taskContext, newPayloadIndex, gSaveMenuSlotIoBuffer, &gSaveMenuBackupLockId) == 1) {
            SaveMenu_HandleWriteError(taskContext, &progressWindowId, newPayloadIndex);
            return 4;
        }
        if (SaveMenu_WriteDirectoryBlock(taskContext, directoryBlock, (latestDirectoryIndex + 1) & 1, &gSaveMenuBackupLockId) == 1) {
            SaveMenu_HandleWriteError(taskContext, &progressWindowId, newPayloadIndex);
            return 4;
        }
        if (rewriteOriginalDirectoryPending != 0) {
            directoryBlock->directorySequence = 0;
            if (SaveMenu_WriteDirectoryBlock(taskContext, directoryBlock, latestDirectoryIndex, &gSaveMenuBackupLockId) == 1) {
                SaveMenu_HandleWriteError(taskContext, &progressWindowId, newPayloadIndex);
                return 4;
            }
        }
        ((SaveMenuSlotRuntimePrefixView *)gSaveMenu)->cachedSlotSummaries[selectedSlotIndex].slotSummary = *slotSummary;
        ((SaveMenuSlotRuntimePrefixView *)gSaveMenu)->cachedSlotSummaries[selectedSlotIndex].summaryPresent = 1;
        SaveData_ResumePlayTime();
        ((SaveMenuSlotRuntimePrefixView *)gSaveMenu)->operationInProgress = 0;
        Obj_CloseAndDestroy(taskContext, &progressWindowId, 0);
        Text_SetPrimaryArgument(selectedSlotIndex + 1);
        SaveMenu_ShowMessageAndWait(taskContext, 0xcb86);
        SaveMenu_SetRememberedSlotIndex((s8)selectedSlotIndex);
        SaveMenu_SetOperationStatus(0);
    }
}

typedef struct {
    u32 summaryPresent;
    u8 pad[0x28 - 4];
} SaveMenuReadErrorSummaryAccess;

typedef struct {
    u8 pad[0x2c];
    u32 operationInProgress;
    u8 pad30[0x1ec - 0x30];
    SaveMenuReadErrorSummaryAccess cachedSlotSummaries[1];
} SaveMenuReadErrorAccess;


void SaveMenu_CloseAndHandleSlotReadError(SaveMenuTaskContext *taskContext, u32 *messageWindowIdInOut, s32 slotIndex, u32 showTerminalMessage)
{
    Obj_CloseAndDestroy(taskContext, messageWindowIdInOut, 0);
    if (showTerminalMessage != 0) {
        SaveMenu_ShowTerminalMessage(taskContext, 0x90ab);
    }
    ((SaveMenuReadErrorAccess *)gSaveMenu)->operationInProgress = 0;
    Text_SetPrimaryArgument(slotIndex + 1);
    SaveMenu_ShowMessageAndWait(taskContext, 0xcb83);
    ((SaveMenuReadErrorAccess *)gSaveMenu)->cachedSlotSummaries[slotIndex].summaryPresent = 0;
}

void SaveMenu_HandleSlotReadError(SaveMenuTaskContext *taskContext, u32 *unusedMessageWindowIdInOut, s32 slotIndex, u32 showTerminalMessage)
{
    if (showTerminalMessage != 0) {
        SaveMenu_ShowTerminalMessage(taskContext, 0x90ab);
    }
    ((SaveMenuReadErrorAccess *)gSaveMenu)->operationInProgress = 0;
    Text_SetPrimaryArgument(slotIndex + 1);
    SaveMenu_ShowMessageAndWait(taskContext, 0xcb83);
    ((SaveMenuReadErrorAccess *)gSaveMenu)->cachedSlotSummaries[slotIndex].summaryPresent = 0;
}

#pragma push
extern SaveMetadata *SaveData_GetMetadata(void);

#pragma opt_lifetimes off
#pragma opt_propagation off
void SaveMenu_SanitizeMetadataByteArrays(void)
{
    u8 *metadataBytes;
    s32 byteLimit;
    s32 i;

    SaveData_GetMainBlock();
    metadataBytes = SaveData_GetMetadata()->nameEntryModeOneText;
    byteLimit = Text_GetEncodedGlyphLimit();
    i = 0;
    goto c1;
b1:
    if (metadataBytes[i] >= byteLimit) metadataBytes[i] = 2;
    i++;
c1:
    if (i < 0x14) goto b1;
    metadataBytes = SaveData_GetMetadata()->nameEntryModeZeroText;
    i = 0;
    goto c2;
b2:
    if (metadataBytes[i] >= byteLimit) metadataBytes[i] = 2;
    i++;
c2:
    if (i < 0x14) goto b2;
}

#pragma opt_lifetimes reset

#pragma opt_propagation reset
#pragma pop

typedef struct {
    s8 b[0x2c];
} SaveMenuPayloadRecordLoadView;

typedef struct {
    SaveMenuPayloadRecordLoadView s[5];
} SaveMenuDirectoryBlockLoadView;

typedef struct {
    SaveMenuDirectoryBlockLoadView blocks[2];
} SaveMenuLoadedDirectoryStorage;

typedef struct {
    u8 pad[0x2c];
    u32 operationInProgress;
} SaveMenuSlotLoadAccess;


extern s32 SaveMenu_GetLatestDirectoryIndex(void *buf);
extern s32 SaveMenu_FindSlotPayloadIndex(void *directoryBlock, s32 saveSlotIndex);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern s32 EventScript_QueueSceneEntry(s32 a);
extern void WorldMap_ResetMenuResumeStates(void);

u32 SaveMenu_LoadSlot(SaveMenuTaskContext *taskContext)
{
    SaveMenuLoadedDirectoryStorage directoryBlocks;
    u32 progressWindowId;
    s32 directoryIndex;
    s32 payloadIndex;
    SaveMenuDirectoryBlockLoadView *directoryBlock;
    s32 selectedSlotIndex;
    s32 payloadReadResult;

    selectedSlotIndex = SaveMenu_GetRememberedSlotIndex();
    for (;;) {
        selectedSlotIndex = SaveMenu_SelectSlot(taskContext, SaveMenu_GetMode(), selectedSlotIndex);
        if (selectedSlotIndex < 0) {
            return 0;
        }
        Text_SetPrimaryArgument(selectedSlotIndex + 1);
        if (Obj_RunMessagePromptAndCompareChoice(taskContext, 0xcb88, 0x40, 0, 0, 0) != 0) {
            continue;
        }
        taskContext->yieldCallback(8);
        ((SaveMenuSlotLoadAccess *)gSaveMenu)->operationInProgress = 1;
        progressWindowId = SaveMenu_OpenMessageWindow(taskContext, 0xcb89, 0x40);
        if (SaveMenu_ReadDirectoryBlocks(taskContext, &directoryBlocks, &gSaveMenuBackupLockId) == 1) {
            SaveMenu_CloseAndHandleSlotReadError(taskContext, &progressWindowId, selectedSlotIndex, 1);
            return 0;
        }
        directoryIndex = SaveMenu_GetLatestDirectoryIndex(&directoryBlocks);
        directoryBlock = &directoryBlocks.blocks[directoryIndex];
        if (SaveMenu_ValidateDirectoryBlock(directoryBlock, 0) == 0) {
            SaveMenu_CloseAndHandleSlotReadError(taskContext, &progressWindowId, selectedSlotIndex, 0);
            return 0;
        }
        payloadIndex = SaveMenu_FindSlotPayloadIndex(directoryBlock, selectedSlotIndex);
        if (payloadIndex < 0) {
            SaveMenu_CloseAndHandleSlotReadError(taskContext, &progressWindowId, selectedSlotIndex, 0);
            continue;
        }
        payloadReadResult = SaveMenu_ReadAndDecodeMainPayload(taskContext, payloadIndex, gSaveMenuSlotIoBuffer, &gSaveMenuBackupLockId);
        if (payloadReadResult != 0) {
            if (payloadReadResult == 2 && payloadIndex >= 0) {
                directoryBlock->s[payloadIndex].b[0x31] = 1;
                if (SaveMenu_WriteDirectoryBlock(taskContext, directoryBlock, directoryIndex, &gSaveMenuBackupLockId) == 1) {
                    SaveMenu_ShowTerminalMessage(taskContext, 0x90a7);
                    return 4;
                }
            }
            SaveMenu_CloseAndHandleSlotReadError(taskContext, &progressWindowId, selectedSlotIndex, payloadReadResult == 1);
            continue;
        }
        MI_CpuCopy8((u8 *)gSaveMenuSlotIoBuffer + 8, SaveData_GetMainBlock(), sizeof(SaveMainBlock));
        SaveMenu_SanitizeMetadataByteArrays();
        taskContext->yieldCallback(0x1e);
        gSaveMenuReturnSceneId = directoryBlock->s[payloadIndex].b[0x52];
        if (SaveMenu_GetMode() == 3) {
            gSaveMenuReturnSceneId = EventScript_QueueSceneEntry(7);
        }
        Obj_CloseAndDestroy(taskContext, &progressWindowId, 0);
        ((SaveMenuSlotLoadAccess *)gSaveMenu)->operationInProgress = 0;
        Text_SetPrimaryArgument(selectedSlotIndex + 1);
        SaveMenu_ShowMessageAndWait(taskContext, 0xcb8a);
        SaveMenu_SetRememberedSlotIndex((s8)selectedSlotIndex);
        SaveMenu_SetOperationStatus(2);
        WorldMap_ResetMenuResumeStates();
        return 1;
    }
}

// linker-alias: gSaveMenuWinMiskTextureName gSaveMenuWinSys1TextureName 0xc .data
// linker-alias: gSaveMenuComFigureTextureName gSaveMenuWinSys1TextureName 0x18 .data
// linker-alias: gSaveMenuWinTitleTextureName gSaveMenuWinSys1TextureName 0x24 .data
// linker-alias: gSaveMenuComSignalTextureName gSaveMenuWinSys1TextureName 0x30 .data
// linker-alias: gSaveMenuDataLayoutName gSaveMenuWinSys1TextureName 0x3c .data
// linker-alias: gSaveMenuHelpLayoutName gSaveMenuWinSys1TextureName 0x44 .data
char gSaveMenuWinSys1TextureName[96] =
    "win_sys_1" "\0\0\0"
    "win_misk" "\0\0\0\0"
    "com_figure" "\0\0"
    "win_title" "\0\0\0"
    "com_signal" "\0\0"
    "Data" "\0\0\0\0"
    "help" "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0";
