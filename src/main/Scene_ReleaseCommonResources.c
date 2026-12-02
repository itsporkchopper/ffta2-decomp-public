#include "event_script_scene_state.h"

extern u32 gUiWindowSharedStatusLayoutResource;
extern u32 gUiWindowSharedHelpLayoutResource;
extern void UiWindow_ReleaseSharedWindows(s32 a);
extern void UiResource_FreeLoadedData(u32 resourceData);
extern void Scene_ReleaseSharedWindowTextures(void);
extern void Battle_ReleaseCurrentActionList(void);

void Scene_ReleaseCommonResources(void)
{
    if (gEventScriptSceneTransitionAndResourceStateStorage.commonResourceRequestFlag == 0) {
        return;
    }
    UiWindow_ReleaseSharedWindows(0);
    UiResource_FreeLoadedData(gUiWindowSharedStatusLayoutResource);
    gUiWindowSharedStatusLayoutResource = 0;
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    Scene_ReleaseSharedWindowTextures();
    Battle_ReleaseCurrentActionList();
    gEventScriptSceneTransitionAndResourceStateStorage.commonResourceRequestFlag = 0;
}
