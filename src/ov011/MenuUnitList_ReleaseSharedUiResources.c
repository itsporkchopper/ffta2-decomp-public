#include "types.h"

extern void *gUiWindowSharedStatusLayoutResource;
extern void *gUiWindowSharedHelpLayoutResource;
extern void UiWindow_ReleaseSharedWindows(s32);
extern void UiResource_FreeLoadedData(void *);
extern void Scene_ReleaseSharedWindowTextures(void);

void MenuUnitList_ReleaseSharedUiResources(void) {
    UiWindow_ReleaseSharedWindows(0);
    UiResource_FreeLoadedData(gUiWindowSharedStatusLayoutResource);
    gUiWindowSharedStatusLayoutResource = 0;
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    Scene_ReleaseSharedWindowTextures();
}
