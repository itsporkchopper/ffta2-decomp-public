#include "types.h"

typedef struct O {
    u8 pad0[0x274];
    u8 sub[4];
    s16 h278;
    u8 pad27a[2];
    s32 f27c;
    s32 f280;
    u8 pad284[0x38c - 0x284];
    u32 pad_b : 1;
    u32 g1 : 1;
} O;
extern void Obj_BuildWindowTextPage(O *o, void *sub, s32 a, s32 b, s32 c, s32 d);

void Obj_BuildNextFramedWindowTextPage(O *o)
{
    s32 d = o->f280;
    Obj_BuildWindowTextPage(o, o->sub, d, o->h278 - (d - o->f27c), 0, o->g1);
}
