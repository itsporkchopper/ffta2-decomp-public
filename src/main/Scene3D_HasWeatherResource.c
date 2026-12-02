#include "types.h"
typedef struct {
    u8 p0[0x38];
    u8 weatherTextureResourceId;
    u8 p39[0xb];
    u8 environmentState;
} EnvironmentContextView;
extern EnvironmentContextView *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
BOOL Scene3D_HasWeatherResource(void)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->environmentState != 5) {
        return 0;
    }
    return gScene3DEnvironmentContextPointerStorage->weatherTextureResourceId != 0xff;
}
