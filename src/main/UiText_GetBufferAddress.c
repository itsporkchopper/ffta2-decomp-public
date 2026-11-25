#include "types.h"
typedef struct { u8 pad[0x10]; u8 f10; u8 f11; u8 f12; s8 f13; u8 pad2[8]; u32 f1c_0 : 1; u32 f1c_1 : 1; } Cx;
typedef struct { u32 pad0; Cx *x; u8 pad[0x10]; s32 f18; } O;
s32 UiText_GetBufferAddress(O *o)
{
    Cx *x = o->x;
    if (!x->f1c_1) {
        return o->f18;
    }
    return o->f18 + x->f13 * (x->f12 << 6);
}
