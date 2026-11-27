#include "types.h"

typedef struct O { u8 pad0[0x300]; s16 pad300[0x54 / 2]; s16 ids[10]; s16 ids2[10]; } O;
extern void TextObject_DestroyById(s32 id);

#pragma opt_lifetimes off
void Obj_DestroyFramedWindowTextObjects(O *o)
{
    s32 i = 0;
    goto c1;
b1:
    if (o->ids[i] != -1) {
        TextObject_DestroyById(o->ids[i]);
        o->ids[i] = -1;
    }
    i++;
c1:
    if (i < 10) goto b1;
    i = 0;
    goto c2;
b2:
    if (o->ids2[i] != -1) {
        TextObject_DestroyById(o->ids2[i]);
        o->ids2[i] = -1;
    }
    i++;
c2:
    if (i < 10) goto b2;
}
