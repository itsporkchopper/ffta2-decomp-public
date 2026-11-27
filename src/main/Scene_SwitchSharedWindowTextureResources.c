#include "types.h"
extern void Scene_ReleaseSharedWindowTextures(void);
extern void Scene_EnsureSharedWindowTextures(void);
extern u32 Scene_FinishSharedWindowTextureRebinding(void);
u32 Scene_SwitchSharedWindowTextureResources(u32 k) {
    switch (k) {
    case 0:
        Scene_ReleaseSharedWindowTextures();
        break;
    case 1:
        Scene_EnsureSharedWindowTextures();
        if (Scene_FinishSharedWindowTextureRebinding() == 0) {
            return 0;
        }
        break;
    }
    return 1;
}
