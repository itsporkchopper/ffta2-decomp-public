#include "types.h"
extern s32 Map_IsInitialized();
extern void Scene3D_SetEnvironmentLayerAlpha();
void Map_SetEnvironmentLayerAlpha(s32 a, s32 b)
{
    Map_IsInitialized();
    switch (a) {
    case 1:
    case 2:
        Scene3D_SetEnvironmentLayerAlpha(a, b);
        break;
    }
}
