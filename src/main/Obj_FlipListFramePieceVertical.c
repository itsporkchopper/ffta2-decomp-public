#include "types.h"
typedef struct { u8 pad[8]; s32 w8, wc, w10, w14, w18, w1c, w20, w24; } E;
typedef struct { u8 pad[0x18]; E e[1]; } O;

void Obj_FlipListFramePieceVertical(O *o, s32 i)
{
    E *e = &o->e[i];
    s32 t;
    t = e->w18;
    e->w18 = e->w1c;
    e->w1c = t;
    t = e->w20;
    e->w20 = e->w24;
    e->w24 = t;
    e->w18 -= 0x1000;
    e->w24 -= 0x1000;
    if (i != 3 && i != 4 && i != 5) goto go;
    return;
go:
    e->w1c -= 0x1000;
    e->w20 -= 0x1000;
}
