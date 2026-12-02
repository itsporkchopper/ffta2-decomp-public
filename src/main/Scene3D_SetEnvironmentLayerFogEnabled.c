#include "types.h"
typedef struct {
    u32 b0 : 3;
    u32 textureLayerFogEnabled : 1;
    u32 backdropLayerFogEnabled : 1;
} EnvironmentFlags;
typedef struct {
    u8 p0[0x40];
    EnvironmentFlags environmentFlags;
} EnvironmentContextView;
extern EnvironmentContextView *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
void Scene3D_SetEnvironmentLayerFogEnabled(s32 layerIndex, u8 enabled)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return;
    }
    switch (layerIndex) {
    case 1:
        gScene3DEnvironmentContextPointerStorage->environmentFlags.textureLayerFogEnabled = enabled;
        return;
    case 2:
        gScene3DEnvironmentContextPointerStorage->environmentFlags.backdropLayerFogEnabled = enabled;
        return;
    }
}
