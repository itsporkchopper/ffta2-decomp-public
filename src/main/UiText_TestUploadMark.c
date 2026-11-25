#include "types.h"
typedef struct { u8 pad[0x10]; u8 f10; u8 f11; u8 f12; s8 f13; u8 pad2[8]; u32 f1c_0 : 1; u32 f1c_1 : 1; } Cx;
typedef struct { u32 pad0; Cx *x; u8 pad[0xc]; u16 f14; } O;
s32 UiText_TestUploadMark(O *o)
{
    Cx *x = o->x;
    if (!x->f1c_1) {
        return o->f14;
    }
    return (o->f14 >> x->f12) & 1;
}
