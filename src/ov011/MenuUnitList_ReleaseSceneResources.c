#include "types.h"

extern u16 *Scene_GetPreviousState(void);
extern s32 PartyMenu_GetEntryMode(void);
extern void Scene_SetSharedUiMessageUnloadGate(s32);
extern void Scene_StopRuntimeTasks(void);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void Scene_ReleaseLoadedUiResources(void);
extern void SystemData_FreeTable(s32);
extern void MsgGroup_Unload(s32);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void GraphicsHeap_Shutdown(void);

void MenuUnitList_ReleaseSceneResources(void) {
    u16 *p = Scene_GetPreviousState();
    if (p[0] == 2 && p[1] == 0) {
        if (PartyMenu_GetEntryMode() == 4) {
            Scene_SetSharedUiMessageUnloadGate(0);
        }
    }
    Scene_StopRuntimeTasks();
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    Scene_ReleaseLoadedUiResources();
    if (PartyMenu_GetEntryMode() == 5) {
        SystemData_FreeTable(0xc);
    }
    if (PartyMenu_GetEntryMode() == 5) {
        MsgGroup_Unload(0x32);
    }
    MsgGroup_Unload(0x34);
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    GraphicsHeap_Shutdown();
}
