#include "types.h"

extern void *gUiWindowSharedStatusLayoutResource;
extern void *data_0212f280;
extern void UiWindow_ReleaseSharedWindows(s32);
extern void UiResource_FreeLoadedData(void *);
extern void Scene_ReleaseSharedWindowTextures(void);

void MenuUnitList_ReleaseSharedUiResources(void) {
    UiWindow_ReleaseSharedWindows(0);
    UiResource_FreeLoadedData(gUiWindowSharedStatusLayoutResource);
    gUiWindowSharedStatusLayoutResource = 0;
    UiResource_FreeLoadedData(data_0212f280);
    data_0212f280 = 0;
    Scene_ReleaseSharedWindowTextures();
}
