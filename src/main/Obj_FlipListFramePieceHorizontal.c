#include "types.h"
typedef struct { u8 pad[8]; s32 w8, wc, w10, w14, w18, w1c, w20, w24; } E;
typedef struct { u8 pad[0x18]; E e[1]; } O;

void Obj_FlipListFramePieceHorizontal(O *o, s32 i)
{
    E *e = &o->e[i];
    s32 t;
    t = e->w8;
    e->w8 = e->w14;
    e->w14 = t;
    t = e->wc;
    e->wc = e->w10;
    e->w10 = t;
    e->w8 -= 0x1000;
    e->wc -= 0x1000;
    if (i == 1 || i == 4 || i == 7) return;
    e->w10 -= 0x1000;
    e->w14 -= 0x1000;
}
