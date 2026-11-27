#include "types.h"

typedef struct O { u8 pad0[0x270]; u32 pad_f0 : 2; u32 f2 : 1; u8 pad274[0x300 - 0x274]; s16 pad300[0x54 / 2]; s16 ids[10]; } O;
extern void TextObject_SetVisibleById(s32 id, s32 v);

void Obj_SetFramedWindowTextVisible(O *o, s32 v)
{
    s32 i;
    if (o->f2 == 0 && v == 1) return;
    i = 0;
    goto cond;
body:
    if (o->ids[i] != -1) {
        TextObject_SetVisibleById(o->ids[i], v);
    }
    i++;
cond:
    if (i < 10) goto body;
}
