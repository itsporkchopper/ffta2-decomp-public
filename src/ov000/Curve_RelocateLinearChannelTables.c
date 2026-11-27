#include "types.h"
typedef struct { s32 x, y, z, w; } V4;

V4 *Curve_RelocateLinearChannelTables(V4 *v, s32 k)
{
    v->x = v->x + k;
    v->y = v->y + k;
    return v + 1;
}
