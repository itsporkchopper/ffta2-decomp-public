#include "types.h"
typedef struct {
    u8 pad0[0x10];
    s16 x10;
    s16 x12;
    u16 w14;
    u8 b16;
    u8 pad17[0x1b0 - 0x17];
    s32 f1b0;
    u8 pad1b4[0x20c - 0x1b4];
    s32 f20c;
    u8 pad210[0x678 - 0x210];
    s32 f678;
    s32 f67c;
    s32 f680;
    s32 f684;
    u8 pad688[0x68d - 0x688];
    u8 b68d;
    u8 pad68e[0x694 - 0x68e];
    s16 x694;
    s16 x696;
    u8 pad698[0x904 - 0x698];
    s16 x904;
} O;
typedef struct {
    u8 pad0[0xc];
    s32 f0c;
    s16 s10_pad;
    s16 pad12;
    s16 s14;
    s16 s16v;
} C;

#pragma opt_common_subs off
void Obj_ConfigureListWindowHeightAndPlacement(O *o, C *c)
{
    s32 a, b, d;
    if (o->f67c == 0) {
        if (o->f684 == 0) {
            a = 2;
            b = 6;
            d = 0xe;
        } else {
            a = 4;
            b = a;
            d = 0xd;
        }
        if (o->f1b0 == 0) o->b16 = b + (a + (o->b68d << 4));
        else if (o->f20c == 0) o->b16 = b + (d + (o->b68d << 4));
        else o->b16 = b + (d * 2 + (o->b68d << 4));
    } else if (o->f67c == 1) {
        o->b16 = (o->b68d << 4) + 0x18;
    } else if (o->f67c == 2) {
        o->b16 = (o->b68d << 4) + 0x17;
    }
    o->x904 = 0;
    if (o->f67c == 2) {
        o->x904 = 0x11;
    } else if (o->f1b0 == 0) {
        if (o->f684 == 0) o->x904 = 2;
        else o->x904 = 4;
    } else {
        if (o->f684 == 0) o->x904 = 0xe;
        else o->x904 = 0xd;
    }
    switch (o->f680) {
    case 0:
    case 3:
        if (c->f0c == 0 || c->f0c == 2) o->x10 = c->s14;
        else o->x10 = 0x100 - o->w14 + c->s14;
        if (c->f0c == 0 || c->f0c == 1) o->x12 = c->s16v;
        else o->x12 = 0xc0 - o->b16 + c->s16v;
        o->x694 = 0;
        o->x696 = 0;
        if (o->f678 != 3) return;
        o->x10 = 0x80 - (o->w14 / 2);
        return;
    case 1:
        o->x10 = 0x100;
        if (c->f0c == 0 || c->f0c == 1) o->x12 = c->s16v;
        else o->x12 = 0xc0 - o->b16 + c->s16v;
        o->x694 = 0x100 - o->w14 + c->s14;
        o->x696 = 0;
        if (o->f678 != 3) return;
        o->x694 = 0x80 - (o->w14 / 2);
        return;
    case 2:
        o->x10 = -1 - o->w14;
        if (c->f0c == 0 || c->f0c == 1) o->x12 = c->s16v;
        else o->x12 = 0xc0 - o->b16 + c->s16v;
        o->x694 = c->s14;
        o->x696 = 0;
        if (o->f678 != 3) return;
        o->x694 = 0x80 - (o->w14 / 2);
        return;
    }
}
