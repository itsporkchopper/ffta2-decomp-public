#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } TaskContextAccess;

typedef struct {
    u32 layoutHandle;
    void *windowObject;
    void *w8;
    void *wc;
    void *w10;
    void *w14;
    u8 pad18[0x30 - 0x18];
    void *audioHandle;
} SaveMenuLifecycleAccess;

extern SaveMenuLifecycleAccess *gSaveMenu;
extern u16 gSaveMenuBackupLockId;
extern void *gSaveMenuSlotIoBuffer;
extern void *gSaveMenuRewriteSourceBuffer;
extern u32 gUiWindowSharedHelpLayoutResource;

extern void SndPlayer_FadeVolume(void *a, s32 b, s32 c);
extern void Graphics_RequestScreenFadeFromFlags(s32 a, s32 b, s32 c);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern void SndPlayer_UnloadArchive(void *a);
extern void OS_ReleaseLockID(u32 a);
extern void FileEntry_SetBackupActivityMarker(s32 a);
extern void UiObj_RequestDestroy(void *a);
extern s32 UiObj_TestRegistryAbsence(void *a);
extern void UiTextPanel_ReleaseGroup(void);
extern s32 SaveMenu_GetOperationStatus(void);
extern void System_ShowAgbCartridgeCompatibilityMessageOnce(void *a, s32 b);
extern void Task_Kill(void *a);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(u32 a);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void Mem_Free(void *a);
extern void GraphicsHeap_Shutdown(void);
extern void WorldMap_ResetMenuSelectionsAndResumeStates(void);
extern void SoftReset_ClearInhibit(s32 a);

void SaveMenu_Shutdown(TaskContextAccess *taskContext)
{
    s32 one;
    void *registryTarget;

    SndPlayer_FadeVolume(gSaveMenu->audioHandle, 0x1e, 0);
    Graphics_RequestScreenFadeFromFlags(1, 0x1e, 0);
    one = 1;
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete()) break;
        taskContext->cb(one);
    }
    SndPlayer_UnloadArchive(gSaveMenu->audioHandle);
    OS_ReleaseLockID(gSaveMenuBackupLockId);
    gSaveMenuBackupLockId = 0;
    FileEntry_SetBackupActivityMarker(0);
    UiObj_RequestDestroy(gSaveMenu->windowObject);
    one = 1;
    registryTarget = gSaveMenu->windowObject;
    for (;;) {
        if (UiObj_TestRegistryAbsence(registryTarget)) break;
        taskContext->cb(one);
    }
    UiTextPanel_ReleaseGroup();
    if (SaveMenu_GetOperationStatus() == 2) {
        System_ShowAgbCartridgeCompatibilityMessageOnce(taskContext, 1);
    }
    one = 1;
    registryTarget = 0;
    for (;;) {
        if (UiObj_TestRegistryAbsence(registryTarget)) break;
        taskContext->cb(one);
    }
    Task_Kill(gSaveMenu->w8);
    Task_Kill(gSaveMenu->wc);
    Task_Kill(gSaveMenu->w10);
    Task_Kill(gSaveMenu->w14);
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(gSaveMenu->layoutHandle);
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
