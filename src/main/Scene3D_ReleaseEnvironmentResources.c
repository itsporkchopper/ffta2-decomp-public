#include "types.h"

typedef struct {
    u8 p0[0x44];
    u8 environmentState;
    u8 p45[0x2b];
    void *weatherTexture;
    void *elements;
    u8 p78[8];
    void *weatherCommandDataAddress;
    void *backdropCommandDataAddress;
} EnvironmentContextView;

extern EnvironmentContextView *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern void UiTexture_Release(void *);
extern void Mem_Free(void *);

static inline void fr(void *p)
{
    if (p != 0) {
        Mem_Free(p);
    }
}

BOOL Scene3D_ReleaseEnvironmentResources(void)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->environmentState != 5) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->weatherTexture != 0) {
        UiTexture_Release(gScene3DEnvironmentContextPointerStorage->weatherTexture);
        gScene3DEnvironmentContextPointerStorage->weatherTexture = 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->weatherCommandDataAddress != 0) {
        fr(gScene3DEnvironmentContextPointerStorage->weatherCommandDataAddress);
        gScene3DEnvironmentContextPointerStorage->weatherCommandDataAddress = 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->backdropCommandDataAddress != 0) {
        fr(gScene3DEnvironmentContextPointerStorage->backdropCommandDataAddress);
        gScene3DEnvironmentContextPointerStorage->backdropCommandDataAddress = 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->elements != 0) {
        fr(gScene3DEnvironmentContextPointerStorage->elements);
        gScene3DEnvironmentContextPointerStorage->elements = 0;
    }
    gScene3DEnvironmentContextPointerStorage = 0;
    return 1;
}
