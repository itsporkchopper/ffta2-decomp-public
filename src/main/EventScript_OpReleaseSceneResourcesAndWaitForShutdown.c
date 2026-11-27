#include "types.h"
extern void Scene_ReleaseCommonResources(void);
extern void MenuGraphics_PollShutdownAfterFade(void);
s32 EventScript_OpReleaseSceneResourcesAndWaitForShutdown(u8 *self, u8 *cmd) {
    Scene_ReleaseCommonResources();
    *(void **)(self + 0x1c) = (void *)MenuGraphics_PollShutdownAfterFade;
    return 0x15;
}
