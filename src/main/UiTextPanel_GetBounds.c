#include "types.h"

typedef struct Part {
    u8 pad0[0xc];
    s16 fc;
    s16 fe;
    u16 f10;
    u16 f12;
} Part;

typedef struct Obj {
    u8 pad0[0x1c];
    s16 f1c;
    s16 f1e;
    u8 pad20[4];
    u8 f24[0x58];
    s32 f7c;
    u8 pad80;
    u8 f81;
    u8 pad82[4];
    s8 f86;
} Obj;

typedef struct Out {
    s32 x;
    s32 y;
    s32 r;
    s32 b;
} Out;

extern Part *UiElement_FindById(void *p, s32 n);

void UiTextPanel_GetBounds(Obj *o, Out *out)
{
    Part *a;
    Part *b;

    if (o == 0) return;
    a = UiElement_FindById(o->f24, 0);
    b = UiElement_FindById(o->f24, 1);
    if (out == 0) return;
    if (o->f86 != 0) {
        out->x = o->f1c + b->fc;
        out->y = o->f1e + b->fe - 2;
        out->r = a->f10 + (out->x + b->f10);
        out->b = out->y + b->f12 + 2;
        if ((o->f7c == 0x11 && o->f81 == 0) || (o->f7c == 0x13 && o->f81 == 0)) {
            out->y = out->y - 0x20;
        }
    } else {
        out->x = o->f1c + a->fc;
        out->y = o->f1e + a->fe - 2;
        out->r = b->f10 + (out->x + a->f10);
        out->b = out->y + a->f12 + 2;
    }
}
