#include "types.h"
typedef struct {
    u8 p0[0x38];
    u8 f38;
    u8 p39[0xb];
    u8 f44;
} G;
extern G *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
BOOL Scene3D_HasWeatherResource(void)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->f44 != 5) {
        return 0;
    }
    return gScene3DEnvironmentContextPointerStorage->f38 != 0xff;
}
