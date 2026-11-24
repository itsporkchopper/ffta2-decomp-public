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
extern G *data_021315e4;
extern s32 func_020d3d18(void);
extern void func_020d52e0(G *);
extern void func_020d4be0(G *);
void Scene3D_DrawScreenLayers(void)
{
    G *g;
    if (func_020d3d18() == 0) {
        return;
    }
    g = data_021315e4;
    if (g->f44 != 5) {
        return;
    }
    if (g->f40.f5 == 0) {
        if (g->f40.f6 == 0) {
            return;
        }
    }
    if (g->f40.f5 != 0) {
        func_020d52e0(g);
    }
    *(vu16 *)0x4000060 = (u16)((*(vu16 *)0x4000060 & ~0x3000) | 4);
    *(vu16 *)0x4000340 = 0;
    *(vu16 *)0x4000060 = (u16)((*(vu16 *)0x4000060 & ~0x3000) | 8);
    g = data_021315e4;
    if (g->f40.f6 == 0) {
        return;
    }
    func_020d4be0(g);
}
