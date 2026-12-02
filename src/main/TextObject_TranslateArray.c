#include "types.h"

typedef struct O { u8 pad0[0xa]; s16 x; s16 y; } O;

void TextObject_TranslateArray(O **arr, s32 n, s32 xDelta, s32 yDelta)
{
    s32 i = 0;
    O *o;
    goto cond;
body:
    o = arr[i];
    if (o != 0) {
        o->x += xDelta;
        o->y += yDelta;
    }
    i++;
cond:
    if (i < n) goto body;
}
