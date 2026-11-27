#include "types.h"
typedef struct {
    u32 b0 : 5;
    s32 f5 : 1;
    s32 f6 : 1;
} Fl;
typedef struct {
    u8 p0[0x40];
    Fl f40;
    u8 f44;
} G;
extern G *gScene3DEnvironmentContextPointerStorage;
extern s32 Scene3D_HasMapEnvironmentContext(void);
extern void Scene3D_DrawBackdropGradient(G *);
extern void Scene3D_DrawEnvironmentTextureElements(G *);
void Scene3D_DrawScreenLayers(void)
{
    G *g;
    if (Scene3D_HasMapEnvironmentContext() == 0) {
        return;
    }
    g = gScene3DEnvironmentContextPointerStorage;
    if (g->f44 != 5) {
        return;
    }
    if (g->f40.f5 == 0) {
        if (g->f40.f6 == 0) {
            return;
        }
    }
    if (g->f40.f5 != 0) {
        Scene3D_DrawBackdropGradient(g);
    }
    *(vu16 *)0x4000060 = (u16)((*(vu16 *)0x4000060 & ~0x3000) | 4);
    *(vu16 *)0x4000340 = 0;
    *(vu16 *)0x4000060 = (u16)((*(vu16 *)0x4000060 & ~0x3000) | 8);
    g = gScene3DEnvironmentContextPointerStorage;
    if (g->f40.f6 == 0) {
        return;
    }
    Scene3D_DrawEnvironmentTextureElements(g);
}
