#include "types.h"

typedef struct O { u8 pad0[0xa]; s16 x; s16 y; } O;

void func_0204c8d8(O **arr, s32 n, s32 dx, s32 dy)
{
    s32 i = 0;
    O *o;
    goto cond;
body:
    o = arr[i];
    if (o != 0) {
        o->x += dx;
        o->y += dy;
    }
    i++;
cond:
    if (i < n) goto body;
}
