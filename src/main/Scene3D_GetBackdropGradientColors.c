#include "assert_size.h"
#include "types.h"
typedef struct {
    u8 p0[0x44];
    u8 environmentState;
    u8 p45[3];
    u8 gradientStopCount;
    u8 pad49;
    u16 gradientStopPositionsFx12[8];
    u16 gradientStopColorsBgr555[8];
} EnvironmentContextView;
SYSTEM_DATA_ASSERT_SIZE(EnvironmentContextView, 0x6a);
extern EnvironmentContextView *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
u16 *Scene3D_GetBackdropGradientColors(u8 *gradientStopCountOut)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->environmentState != 5) {
        return 0;
    }
    if (gradientStopCountOut != 0) {
        *gradientStopCountOut = gScene3DEnvironmentContextPointerStorage->gradientStopCount;
    }
    if (gScene3DEnvironmentContextPointerStorage->gradientStopCount == 0) {
        return 0;
    }
    return gScene3DEnvironmentContextPointerStorage->gradientStopColorsBgr555;
}
