#include "types.h"
typedef struct { s32 x, y, z; } V;
extern void VEC_Subtract(s32, s32, V *);
extern s32 FX_Atan2Idx(s32, s32);
extern s32 VEC_Mag(V *);
#pragma opt_propagation off
u8 BattleVisual_GetArrowOrientationIndex(s32 startPointFx12, s32 endPointFx12)
{
    V v, w;
    u32 r4;
    s32 m;
    u32 lim;
    VEC_Subtract(endPointFx12, startPointFx12, &v);
    w = v;
    w.y = 0;
    r4 = FX_Atan2Idx(v.z, v.x);
    m = VEC_Mag(&w);
    lim = 0x7fff;
    if (lim <= (u16)(r4 + 0x800)) m = m * (lim - 0x8000);
    r4 = (u16)(FX_Atan2Idx(v.y, m) + 0x800);
    return r4 >> 12;
}
