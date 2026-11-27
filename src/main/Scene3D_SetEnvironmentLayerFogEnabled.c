#include "types.h"
typedef struct {
    u32 b0 : 3;
    u32 f3 : 1;
    u32 f4 : 1;
} Fl;
typedef struct {
    u8 p0[0x40];
    Fl f40;
} G;
extern G *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
void Scene3D_SetEnvironmentLayerFogEnabled(s32 w, u8 v)
{
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return;
    }
    switch (w) {
    case 1:
        gScene3DEnvironmentContextPointerStorage->f40.f3 = v;
        return;
    case 2:
        gScene3DEnvironmentContextPointerStorage->f40.f4 = v;
        return;
    }
}
