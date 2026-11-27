#include "types.h"

typedef struct O { u8 pad0[0x10]; s16 x; s16 y; u8 pad14[0x300 - 0x14]; s16 pad300[0x54 / 2]; s16 ids[10]; } O;
extern void TextObject_TranslateIdArray(s16 *ids, s32 n, s32 dx, s32 dy);

void Obj_TranslateFramedWindow(O *o, s32 dx, s32 dy)
{
    s16 buf[10];
    u8 n = 0;
    s32 i = 0;
    o->x += dx;
    o->y += dy;
    goto cond;
body:
    {
        s16 v = o->ids[i];
        if (v != -1) {
            buf[n++] = v;
        }
    }
    i++;
cond:
    if (i < 10) goto body;
    TextObject_TranslateIdArray(buf, n, dx, dy);
}
