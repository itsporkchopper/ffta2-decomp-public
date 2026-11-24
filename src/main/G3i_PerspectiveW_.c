#include "types.h"

extern void MTX_PerspectiveW(u32, u32, u32, u32, u32, u32, u32 *);
extern void G3_LoadMtx44(u32 *);

void G3i_PerspectiveW_(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, u32 *buf)
{
    u32 local[16];
    if (buf == 0) {
        buf = local;
    }
    MTX_PerspectiveW(a, b, c, d, e, f, buf);
    if (g != 0) {
        *(vu32 *)0x4000440 = 0;
        G3_LoadMtx44(buf);
    }
}
