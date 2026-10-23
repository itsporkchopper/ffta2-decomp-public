#include "types.h"

typedef struct O { u8 pad0[0xa]; s16 x; } O;

void func_0204cb30(O **arr, s32 n, s16 x)
{
    s32 i = 0;
    goto cond;
body:
    arr[i++]->x = x;
cond:
    if (i < n) goto body;
}
