#include "types.h"

extern struct { u8 pad[9]; u8 f9; } gEventScriptSceneTransitionAndResourceStateStorage;
extern u32 gUiWindowSharedStatusLayoutResource;
extern u32 data_0212f280;
extern void UiWindow_ReleaseSharedWindows(s32 a);
extern void UiResource_FreeLoadedData(u32 a);
extern void Scene_ReleaseSharedWindowTextures(void);
extern void Battle_ReleaseCurrentActionList(void);

void Scene_ReleaseCommonResources(void)
{
    if (gEventScriptSceneTransitionAndResourceStateStorage.f9 == 0) {
        return;
    }
    UiWindow_ReleaseSharedWindows(0);
    UiResource_FreeLoadedData(gUiWindowSharedStatusLayoutResource);
    gUiWindowSharedStatusLayoutResource = 0;
    UiResource_FreeLoadedData(data_0212f280);
    data_0212f280 = 0;
    Scene_ReleaseSharedWindowTextures();
    Battle_ReleaseCurrentActionList();
    gEventScriptSceneTransitionAndResourceStateStorage.f9 = 0;
}
