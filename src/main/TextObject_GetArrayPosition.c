#include "types.h"

typedef struct O { u8 pad0[0xa]; s16 x; s16 y; } O;

void TextObject_GetArrayPosition(O **arr, s32 n, s32 i, s16 *px, s16 *py)
{
    O *o;
    if (i >= n) return;
    if (i < 0) return;
    o = arr[i];
    if (o == 0) return;
    if (px != 0) *px = o->x;
    if (py != 0) *py = o->y;
}
