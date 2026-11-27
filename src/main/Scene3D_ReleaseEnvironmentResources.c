#include "types.h"

typedef struct {
    u8 p0[0x44];
    u8 f44;
    u8 p45[0x2b];
    void *p70;
    void *p74;
    u8 p78[8];
    void *p80;
    void *p84;
} G;

extern G *gScene3DEnvironmentContextPointerStorage;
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
    if (gScene3DEnvironmentContextPointerStorage->f44 != 5) {
        return 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->p70 != 0) {
        UiTexture_Release(gScene3DEnvironmentContextPointerStorage->p70);
        gScene3DEnvironmentContextPointerStorage->p70 = 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->p80 != 0) {
        fr(gScene3DEnvironmentContextPointerStorage->p80);
        gScene3DEnvironmentContextPointerStorage->p80 = 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->p84 != 0) {
        fr(gScene3DEnvironmentContextPointerStorage->p84);
        gScene3DEnvironmentContextPointerStorage->p84 = 0;
    }
    if (gScene3DEnvironmentContextPointerStorage->p74 != 0) {
        fr(gScene3DEnvironmentContextPointerStorage->p74);
        gScene3DEnvironmentContextPointerStorage->p74 = 0;
    }
    gScene3DEnvironmentContextPointerStorage = 0;
    return 1;
}
