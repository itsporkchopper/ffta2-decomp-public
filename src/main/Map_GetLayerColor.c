#include "types.h"
typedef struct { u8 p0[0xd0]; u8 f0, f1, f2; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
extern u16 func_020d61c0();
u16 Map_GetLayerColor(s32 a)
{
    G *g;
    if (Map_IsInitialized() == 0) return 0;
    switch (a) {
    case 0:
        g = gMapControl;
        return g->f0 | (g->f1 << 5) | (g->f2 << 10);
    case 1:
    case 2:
        return func_020d61c0(a);
    }
    return 0;
}
