#include "types.h"
typedef struct { void *s; u8 p4, f5, f6, p7; u16 f8, fa; } H;
typedef struct { u8 p0[0xf0]; u32 ff0; } G;
extern G *gMapControl;
extern H *Map_FindTextureAnimationById();
extern void Map_ApplyTextureAnimationFrame();
BOOL Map_ResetAndStopTextureAnimation(s32 a)
{
    H *h = Map_FindTextureAnimationById(a);
    if (h == 0) return 0;
    Map_ApplyTextureAnimationFrame(h, h->f5, gMapControl->ff0);
    h->f8 = 0;
    h->fa = 0;
    return 1;
}
