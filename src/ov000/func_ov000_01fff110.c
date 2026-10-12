#include "types.h"
typedef struct { s32 x, y, z, w; } V4;

V4 *func_ov000_01fff110(V4 *v, s32 k)
{
    v->x = v->x + k;
    v->y = v->y + k;
    return v + 1;
}
