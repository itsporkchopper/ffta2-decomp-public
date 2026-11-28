#include "types.h"

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } TaskContextAccess;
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

extern SaveMenuLifecycleAccess *gSaveMenu;
extern void *gSaveMenuSlotIoBuffer;
extern void *gSaveMenuRewriteSourceBuffer;
extern u8 gSaveMenuReturnSceneId;
extern u8 gSaveMenuBackupLockId[];
extern u8 gSaveMenuWinSys1TextureName[];
extern u8 gSaveMenuWinMiskTextureName[];
extern u8 gSaveMenuComFigureTextureName[];
extern u8 gSaveMenuWinTitleTextureName[];
extern u8 gSaveMenuComSignalTextureName[];
extern u8 gSaveMenuDataLayoutName[];
extern u8 gSaveMenuHelpLayoutName[];
extern u32 gUiWindowSharedHelpLayoutResource;

extern void SoftReset_SetInhibit(s32 inhibitBitIndex);
extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32 chunkByteCount);
extern void *Mem_AllocFromHeap(s32 heapId, s32 byteCount, s32 c, s32 fromFront);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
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
extern void SaveMenu_HandleWindowMessage(void);

u32 SaveMenu_Initialize(TaskContextAccess *taskContext)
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
    gSaveMenu->uiUpdateTaskAddress = Task_Create(6, Scene_UpdateUiTask, 0, 0xa9);
    gSaveMenu->uiDrawTaskAddress = Task_Create(6, Scene_DrawUiTask, 0, 0xad);
    gSaveMenu->deferredSourceFreeTaskAddress = Task_Create(6, GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xb0);
    gSaveMenu->frameSubmissionTaskAddress = Task_Create(6, Graphics_SubmitFrameCommandsTask, 0, 0xac);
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
    gSaveMenu->layoutHandle = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gSaveMenuHelpLayoutName, 2);
    yieldDelay = 1;
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        taskContext->yieldCallback(yieldDelay);
    }
    gSaveMenu->audioHandle = EventAudio_LoadMidi(0x2c);
    yieldDelay = 1;
    for (;;) {
        if (SndPlayer_FinishArchiveLoad(gSaveMenu->audioHandle)) break;
        taskContext->yieldCallback(yieldDelay);
    }
    UiTextPanel_AcquireGroup();
    gSaveMenu->windowObject = (u32)UiObj_Create(0, 0x1c4, SaveMenu_HandleWindowMessage, 0);
    yieldDelay = 1;
    for (;;) {
        if (FileEntry_AreAllDone()) break;
        taskContext->yieldCallback(yieldDelay);
    }
    FileEntry_SetReadChunkSize(0x800);
    FileEntry_SetBackupActivityMarker(1);
    backupProbeResult = SaveMenu_ProbeBackupCapacity(gSaveMenuBackupLockId);
    if (backupProbeResult < 0) {
        return 0;
    }
    return CARD_GetBackupTotalSize() >= 0xfe28;
}
