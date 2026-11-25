#include "types.h"
typedef struct { u8 pad[0x10]; u8 f10; u8 f11; u8 f12; s8 f13; u8 pad2[8]; u32 f1c; u32 f1c_b : 32; } Dd;
typedef struct { u8 pad[0x10]; u8 f10; u8 f11; u8 f12; s8 f13; u8 pad2[8]; u32 f1c_0 : 1; u32 f1c_1 : 1; } Cx;
typedef struct { u32 pad0; Cx *x; u8 pad[0xc]; u16 f14; u16 f16; s32 f18; u32 f1c; u32 f20; u16 f24; u8 f26; } O;
extern s32 Heap_AllocById(u32, u32);
void UiText_InitElementData(O *o)
{
    Cx *x = o->x;
    u32 v = 0;
    s32 r;
    if (x->f1c_1) {
        v = x->f11 * (x->f10 * (x->f13 << 6));
    }
    if (v == 0) {
        r = -1;
    } else {
        r = Heap_AllocById(1, v);
    }
    o->f18 = r;
    o->f16 = 0;
    o->f14 = 0;
    o->f24 = 0x7fff;
    o->f26 = 0;
    o->f1c = 0;
    o->f20 = 0;
}
