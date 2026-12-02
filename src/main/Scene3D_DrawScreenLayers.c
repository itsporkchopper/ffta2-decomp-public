#include "types.h"
typedef struct {
    u32 b0 : 5;
    s32 backdropDrawingEnabled : 1;
    s32 weatherDrawingEnabled : 1;
} EnvironmentFlags;
typedef struct {
    u8 p0[0x40];
    EnvironmentFlags environmentFlags;
    u8 environmentState;
} EnvironmentContextView;
extern EnvironmentContextView *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern void Scene3D_DrawBackdropGradient(EnvironmentContextView *);
extern void Scene3D_DrawEnvironmentTextureElements(EnvironmentContextView *);
void Scene3D_DrawScreenLayers(void)
{
    EnvironmentContextView *environmentContext;
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return;
    }
    environmentContext = gScene3DEnvironmentContextPointerStorage;
    if (environmentContext->environmentState != 5) {
        return;
    }
    if (environmentContext->environmentFlags.backdropDrawingEnabled == 0) {
        if (environmentContext->environmentFlags.weatherDrawingEnabled == 0) {
            return;
        }
    }
    if (environmentContext->environmentFlags.backdropDrawingEnabled != 0) {
        Scene3D_DrawBackdropGradient(environmentContext);
    }
    *(vu16 *)0x4000060 = (u16)((*(vu16 *)0x4000060 & ~0x3000) | 4);
    *(vu16 *)0x4000340 = 0;
    *(vu16 *)0x4000060 = (u16)((*(vu16 *)0x4000060 & ~0x3000) | 8);
    environmentContext = gScene3DEnvironmentContextPointerStorage;
    if (environmentContext->environmentFlags.weatherDrawingEnabled == 0) {
        return;
    }
    Scene3D_DrawEnvironmentTextureElements(environmentContext);
}
