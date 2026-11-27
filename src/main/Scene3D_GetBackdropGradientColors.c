#include "types.h"
typedef struct {
    u8 p0[0x44];
    u8 f44;
    u8 p45[3];
    u8 f48;
    u8 p49[0x11];
    u8 f5a[1];
} G;
extern G *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
u8 *Scene3D_GetBackdropGradientColors(u8 *out)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->f44 != 5) {
        return 0;
    }
    if (out != 0) {
        *out = gScene3DEnvironmentContextPointerStorage->f48;
    }
    if (gScene3DEnvironmentContextPointerStorage->f48 == 0) {
        return 0;
    }
    return gScene3DEnvironmentContextPointerStorage->f5a;
}
