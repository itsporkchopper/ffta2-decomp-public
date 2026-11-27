#include "types.h"

extern void Graphics_ConfigureDisplayLayout(s32);
extern void GraphicsHeap_Init(s32);
extern void Scene_InitializeUiResources(s32);
extern void SystemData_LoadTable(s32, s32);
extern void Msg_LoadGroup(s32, s32, s32);
extern void Scene_BeginSharedResourceLoads(s32);
extern s32 Scene_PollSharedResourceLoads(void);
extern void Efx_InitializeSceneRuntime(void);
extern void Scene_StartRuntimeTasks(s32);
extern void EventScript_SetPendingSceneResourceEntryId(s32);
extern void EventScript_CreateQueueTask(s32);
extern void EventScript_ResetAndSelectSceneResources(s32, s32, s32);
extern void EventScript_SetSavedEventFileIndexThunk(s32);
extern void EventScript_Enqueue(s32);
extern void EventScript_SetDefaultOriginSceneId(s32);
extern void Scene_SetSubmode(s32);
extern void EventScript_LoadResourcesFromSavedSelection(s32);
extern void EventScript_RequestQueueStart(void);
extern s32 EventScript_GetOverlayLoadHandshakeState(void);
extern void EventScript_SetOverlayLoadHandshakeState(s32);
extern s32 EventScript_IsQueueActive(void);
extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void EventScript_DestroyQueueTask(void);
extern s32 SystemData_PollLoads(void);
extern s32 SystemData_GetEntryResourceRecord(s32);
extern s32 SystemData_GetMenuEntryDefinition(s32);
extern void MenuWidget_StartEntryGroupDayCountdownThunk(s32, s32);
extern void SystemData_FreeTable(s32);
extern void Scene_StopRuntimeTasks(void);
extern void MsgGroup_Unload(s32);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void GraphicsHeap_Shutdown(void);

void Setup_StepPostInitialEventScene(u32 *self) {
    switch (self[2]) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        Graphics_ConfigureDisplayLayout(9);
        GraphicsHeap_Init(7);
        Scene_InitializeUiResources(7);
        SystemData_LoadTable(0x2c, -1);
        Msg_LoadGroup(8, 0x30, 1);
        Scene_BeginSharedResourceLoads(7);
        self[2] = 4;
        break;
    case 4:
        if (Scene_PollSharedResourceLoads() == 0) return;
        Efx_InitializeSceneRuntime();
        Scene_StartRuntimeTasks(0);
        self[2] = 5;
        break;
    case 5:
        EventScript_SetPendingSceneResourceEntryId(0xffff);
        EventScript_CreateQueueTask(0x82);
        EventScript_ResetAndSelectSceneResources(0xffff, 0, 0);
        EventScript_SetSavedEventFileIndexThunk(0x2a);
        EventScript_Enqueue(0);
        EventScript_SetDefaultOriginSceneId(7);
        Scene_SetSubmode(0);
        EventScript_LoadResourcesFromSavedSelection(0);
        EventScript_RequestQueueStart();
        self[2] = 6;
        break;
    case 6:
        if (EventScript_GetOverlayLoadHandshakeState() == 1) self[2] = 7;
        break;
    case 7:
        EventScript_SetOverlayLoadHandshakeState(2);
        self[2] = 8;
        break;
    case 8:
        if (EventScript_IsQueueActive() == 0) self[2] = 9;
        break;
    case 9:
        EventScript_ReleaseResourcesAndResetSelection(1);
        EventScript_DestroyQueueTask();
        SystemData_LoadTable(10, -1);
        SystemData_LoadTable(11, -1);
        self[2] = 10;
        break;
    case 10: {
        s32 a, b;
        if (SystemData_PollLoads() == 0) return;
        a = SystemData_GetEntryResourceRecord(1);
        b = SystemData_GetMenuEntryDefinition(1);
        MenuWidget_StartEntryGroupDayCountdownThunk(1, 1);
        EventScript_ResetAndSelectSceneResources(1, a, b);
        EventScript_SetSavedEventFileIndexThunk(0x67);
        EventScript_Enqueue(0);
        SystemData_FreeTable(10);
        SystemData_FreeTable(11);
        self[2] = 11;
        break;
    }
    case 11:
        Scene_StopRuntimeTasks();
        MsgGroup_Unload(0x30);
        SystemData_FreeTable(0x2c);
        Efx_ReleaseSceneRuntimeResources();
        Scene_ReleaseUiResources();
        UiTexture_ReleaseAll();
        UiResource_ReleaseAllLoadRequests();
        Scene_NoopUiCleanup();
        GraphicsHeap_Shutdown();
        self[2] = 1;
        break;
    }
}
