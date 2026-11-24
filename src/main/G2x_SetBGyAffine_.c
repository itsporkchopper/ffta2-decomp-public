#include "types.h"

void G2x_SetBGyAffine_(s32 *out, s32 *m, s32 x, s32 y, s32 px, s32 py)
{
    s16 h, l;
    s32 u, v, p, q;
    h = m[1] >> 4; l = m[0] >> 4;
    out[0] = (u16)l | ((u16)h << 16);
    h = m[3] >> 4; l = m[2] >> 4;
    out[1] = (u16)l | ((u16)h << 16);
    v = py - y;
    u = px - x;
    p = (m[0] * u + m[1] * v + (x << 12)) >> 4;
    q = (m[2] * u + m[3] * v + (y << 12)) >> 4;
    out[2] = p;
    out[3] = q;
}
