#include "types.h"

extern void MTX_OrthoW(u32, u32, u32, u32, u32, u32, u32, u32 *);
extern void G3_LoadMtx44(u32 *);

void G3i_OrthoW_(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, s32 h, u32 *buf)
{
    u32 local[16];
    if (buf == 0) {
        buf = local;
    }
    MTX_OrthoW(a, b, c, d, e, f, g, buf);
    if (h != 0) {
        *(vu32 *)0x4000440 = 0;
        G3_LoadMtx44(buf);
    }
}
