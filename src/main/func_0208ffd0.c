#include "types.h"
extern s32 Map_IsInitialized();
extern s32 Scene3D_GetEnvironmentLayerAlpha();
s32 func_0208ffd0(s32 a)
{
    if (Map_IsInitialized() == 0) return 0;
    switch (a) {
    case 0:
        return 0x1f;
    case 1:
    case 2:
        return Scene3D_GetEnvironmentLayerAlpha(a);
    }
    return 0;
}
