#include "types.h"

typedef struct O { u8 pad0[0xa]; s16 x; s16 y; } O;

void TextObject_GetArrayPosition(O **arr, s32 n, s32 i, s16 *xOut, s16 *out)
{
    O *o;
    if (i >= n) return;
    if (i < 0) return;
    o = arr[i];
    if (o == 0) return;
    if (xOut != 0) *xOut = o->x;
    if (out != 0) *out = o->y;
}
