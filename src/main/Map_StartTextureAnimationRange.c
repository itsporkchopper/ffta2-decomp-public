#include "types.h"
typedef struct { u8 f0, f1; u16 f2; } S;
typedef struct { S *s; u8 p4, f5, f6, p7; u16 f8, fa; u32 fc_0 : 1; } H;
typedef struct { u8 p0[0xf0]; u32 ff0; } G;
extern G *gMapControl;
extern H *Map_FindTextureAnimationById();
extern void Map_ApplyTextureAnimationFrame();
BOOL Map_StartTextureAnimationRange(s32 a, s32 b, s32 c)
{
    H *h = Map_FindTextureAnimationById(a);
    s32 n;
    if (h == 0) return 0;
    if (b < 0 || b >= h->s->f1) return 0;
    n = h->s->f1;
    if (c == -1) {
        c = (u8)(n - 1);
    } else {
        if (c < b) return 0;
        if (c < 0 || c >= n) return 0;
    }
    h->f5 = b;
    h->f6 = c;
    h->fc_0 = 0;
    h->fa = 0;
    h->f8 = h->s->f2;
    Map_ApplyTextureAnimationFrame(h, h->f5, gMapControl->ff0);
    return 1;
}
