#include "types.h"
typedef struct {
    u32 b0 : 5;
    u32 backdropDrawingEnabled : 1;
    u32 f6 : 1;
} EnvironmentFlags;
typedef struct {
    u8 p0[0x40];
    EnvironmentFlags environmentFlags;
} EnvironmentContextView;
extern EnvironmentContextView *gScene3DEnvironmentContextPointerStorage;
void Scene3D_SetBackdropDrawingEnabled(u8 enabled)
{
    if (gScene3DEnvironmentContextPointerStorage == 0) {
        return;
    }
    gScene3DEnvironmentContextPointerStorage->environmentFlags.backdropDrawingEnabled = enabled;
}
