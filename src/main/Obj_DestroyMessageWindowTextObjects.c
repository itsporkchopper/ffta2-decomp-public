#include "types.h"

typedef struct O { u8 pad0[0x300]; s16 pad300[0x54 / 2]; s16 ids[3]; } O;
extern void TextObject_DestroyById(s32 id);

void Obj_DestroyMessageWindowTextObjects(O *o)
{
    s32 i = 0;
    goto cond;
body:
    if (o->ids[i] != -1) {
        TextObject_DestroyById(o->ids[i]);
        o->ids[i] = -1;
    }
    i++;
cond:
    if (i < 3) goto body;
}
