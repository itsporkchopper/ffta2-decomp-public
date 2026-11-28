#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } TaskContextAccess;
typedef struct { u32 x; void *p; u8 a; u8 b; u8 c; u8 d; } UiLoadDescriptor;
typedef struct { u16 a; u16 b; } PreviousSceneState;

typedef struct {
    u32 layoutHandle;
    u32 windowObject;
    u32 w8;
    u32 wc;
    u32 w10;
    u32 w14;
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

extern void SoftReset_SetInhibit(s32 a);
extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32 a);
extern void *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern PreviousSceneState *Scene_GetPreviousState(void);
extern void SaveMenu_SetMode(s32 a);
extern void Graphics_ConfigureDisplayLayout(s32 a);
extern void GraphicsHeap_Init(s32 a);
extern void MenuGraphics_ResetSubDisplay(void);
extern void Scene_InitializeUiResources(s32 a);
extern u32 Task_Create(s32 a, void *f, s32 b, s32 c);
extern void Scene_UpdateUiTask(void);
extern void Scene_DrawUiTask(void);
extern void GraphicsTransferQueue_FreeDeferredSourcesTask(void);
extern void Graphics_SubmitFrameCommandsTask(void);
extern u32 UiTexture_GetOrLoad(s32 a, void *p, s32 b, s32 c);
extern void UiDsl_InitLoadDescriptor(void *p);
extern u32 UiDsl_SubmitLoadDescriptor(void *p);
extern u32 UiLayout_Load(void *p, s32 a);
extern s32 UiResource_AreLoadsComplete(void);
extern void *EventAudio_LoadMidi(s32 a);
extern s32 SndPlayer_FinishArchiveLoad(void *a);
extern void UiTextPanel_AcquireGroup(void);
extern void *UiObj_Create(s32 a, s32 b, void *f, s32 c);
extern void FileEntry_SetBackupActivityMarker(s32 a);
extern s32 SaveMenu_ProbeBackupCapacity(void *p);
extern u32 CARD_GetBackupTotalSize(void);
extern void SaveMenu_HandleWindowMessage(void);

u32 SaveMenu_Initialize(TaskContextAccess *taskContext)
{
    PreviousSceneState previousSceneState;
    UiLoadDescriptor loadDescriptor;
    s32 one;
    s32 backupProbeResult;

    SoftReset_SetInhibit(1);
    one = 1;
    for (;;) {
        if (FileEntry_AreAllDone()) break;
        taskContext->cb(one);
    }
    FileEntry_SetReadChunkSize(0x40000);
    gSaveMenuSlotIoBuffer = Mem_AllocFromHeap(6, 0x3408, 3, 1);
    gSaveMenuRewriteSourceBuffer = Mem_AllocFromHeap(6, 0x3408, 3, 1);
    gSaveMenu = Mem_AllocFromHeap(6, 0x264, 3, 1);
    MI_CpuFill8(gSaveMenu, 0, 0x264);
    gSaveMenuReturnSceneId = 9;
    previousSceneState = *Scene_GetPreviousState();
    if (previousSceneState.a == 2 || previousSceneState.a == 10) {
        SaveMenu_SetMode(2);
        gSaveMenuReturnSceneId = 9;
    }
    if (previousSceneState.a == 4) {
        gSaveMenuReturnSceneId = 4;
    }
    Graphics_ConfigureDisplayLayout(4);
    GraphicsHeap_Init(8);
    MenuGraphics_ResetSubDisplay();
    Scene_InitializeUiResources(8);
    gSaveMenu->w8 = Task_Create(6, Scene_UpdateUiTask, 0, 0xa9);
    gSaveMenu->wc = Task_Create(6, Scene_DrawUiTask, 0, 0xad);
    gSaveMenu->w10 = Task_Create(6, GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xb0);
    gSaveMenu->w14 = Task_Create(6, Graphics_SubmitFrameCommandsTask, 0, 0xac);
    UiTexture_GetOrLoad(0, gSaveMenuWinSys1TextureName, 2, 0);
    UiTexture_GetOrLoad(0, gSaveMenuWinMiskTextureName, 2, 0);
    UiTexture_GetOrLoad(0, gSaveMenuComFigureTextureName, 2, 0);
    UiTexture_GetOrLoad(0, gSaveMenuWinTitleTextureName, 2, 0);
    UiTexture_GetOrLoad(0, gSaveMenuComSignalTextureName, 2, 0);
    UiDsl_InitLoadDescriptor(&loadDescriptor);
    loadDescriptor.p = gSaveMenuDataLayoutName;
    loadDescriptor.a = 1;
    loadDescriptor.b = 1;
    loadDescriptor.c = 3;
    loadDescriptor.d = 2;
    gSaveMenu->layoutHandle = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gSaveMenuHelpLayoutName, 2);
    one = 1;
    for (;;) {
        if (UiResource_AreLoadsComplete()) break;
        taskContext->cb(one);
    }
    gSaveMenu->audioHandle = EventAudio_LoadMidi(0x2c);
    one = 1;
    for (;;) {
        if (SndPlayer_FinishArchiveLoad(gSaveMenu->audioHandle)) break;
        taskContext->cb(one);
    }
    UiTextPanel_AcquireGroup();
    gSaveMenu->windowObject = (u32)UiObj_Create(0, 0x1c4, SaveMenu_HandleWindowMessage, 0);
    one = 1;
    for (;;) {
        if (FileEntry_AreAllDone()) break;
        taskContext->cb(one);
    }
    FileEntry_SetReadChunkSize(0x800);
    FileEntry_SetBackupActivityMarker(1);
    backupProbeResult = SaveMenu_ProbeBackupCapacity(gSaveMenuBackupLockId);
    if (backupProbeResult < 0) {
        return 0;
    }
    return CARD_GetBackupTotalSize() >= 0xfe28;
}
