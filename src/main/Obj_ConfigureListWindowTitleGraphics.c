#include "types.h"
#pragma opt_common_subs off

typedef struct { u16 x, y, w, h; } Rect;
typedef struct { u8 pad0[6]; u8 b6; u8 pad1[9]; u8 b10; u8 b11; u16 h12; u8 pad2[0x24]; s32 f38; } Tab;
typedef struct {
    u8 pad0[4];
    s16 w4, w6;
    s32 w8;
    s32 wc;
    s32 w10;
    s32 w14;
    s16 h18, h1a, h1c, h1e;
    u8 b20;
    u8 pad21[3];
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;
    s32 w38;
    s32 w3c;
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4c;
    s32 w50;
    s32 w54;
    u8 b58;
} Sub;
typedef struct {
    u8 pad0[0x1b0];
    s32 f1b0;
    u8 pad1b4[0x20c - 0x1b4];
    s32 f20c;
    u8 pad210[0x264 - 0x210];
    u8 b264;
} O;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x20 - 0x14];
    s32 f20;
    s32 f24;
    u8 b28;
} C;

extern Tab *UiTexture_FindWindowTitle(s32);
extern Rect *UiTexture_GetWindowTitleRect(s32);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(Tab *, s32);

s32 Obj_ConfigureListWindowTitleGraphics(O *o, C *c)
{
    s32 ret;
    Sub *s;
    Tab *t;
    Rect *r;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    s32 hs;
    s32 q;
    Sub *s2;
    Tab *t2;
    Rect *r2;
    s32 x2;
    s32 y2;
    s32 w2;
    s32 h2;
    s32 hs2;
    s32 hh;
    s32 q2;
    s32 hh2;
    o->f1b0 = c->f20;
    o->f20c = c->f24;
    o->b264 = c->b28;
    ret = 0;
    if (o->f1b0 != 0) {
        s = (Sub *)((u8 *)o + 0x1b0);
        t = UiTexture_FindWindowTitle(o->f1b0);
        r = UiTexture_GetWindowTitleRect(o->f1b0);
        x = (r ? r->x : 0) << 12;
        y = (r ? r->y : 0) << 12;
        w = (r ? r->w : 0) << 12;
        h = r ? r->h : 0;
        hs = h << 12;
        s->w24 = t->b6;
        s->w28 = t->b10;
        s->w2c = t->b11;
        s->w30 = t->f38;
        q = Obj_GetWindowPaletteIndex();
        hh = t->h12;
        s->w34 = q * hh + UiTexture_GetPaletteAddress(t, 0);
        s->w38 = x;
        s->w48 = y;
        s->w3c = x;
        s->w4c = y + (h << 12);
        s->w40 = x + w;
        s->w50 = y + (h << 12);
        s->w44 = x + w;
        s->w54 = y;
        if (c->f10 == 0) {
            s->w4 = 4;
            s->w6 = 2;
        } else if (c->f10 == 1) {
            s->w4 = 6;
            s->w6 = 2;
        } else if (c->f10 == 2) {
            s->w4 = 6;
            s->w6 = 2;
        }
        s->w8 = 300;
        s->w10 = w;
        s->w14 = hs;
        s->h18 = 0x7fff;
        s->h1a = 0x7fff;
        s->h1c = 0x7fff;
        s->h1e = 0x7fff;
        s->b20 = 0x1f;
        ret = (r ? r->w : 0) + 0xc;
    }
    if (o->f20c != 0) {
        s2 = (Sub *)((u8 *)o + 0x20c);
        t2 = UiTexture_FindWindowTitle(o->f20c);
        r2 = UiTexture_GetWindowTitleRect(o->f20c);
        x2 = (r2 ? r2->x : 0) << 12;
        y2 = (r2 ? r2->y : 0) << 12;
        w2 = (r2 ? r2->w : 0) << 12;
        h2 = r2 ? r2->h : 0;
        hs2 = h2 << 12;
        s2->w24 = t2->b6;
        s2->w28 = t2->b10;
        s2->w2c = t2->b11;
        s2->w30 = t2->f38;
        q2 = Obj_GetWindowPaletteIndex();
        hh2 = t2->h12;
        s2->w34 = q2 * hh2 + UiTexture_GetPaletteAddress(t2, 0);
        s2->w38 = x2;
        s2->w48 = y2;
        s2->w3c = x2;
        s2->w4c = y2 + (h2 << 12);
        s2->w40 = x2 + w2;
        s2->w50 = y2 + (h2 << 12);
        s2->w44 = x2 + w2;
        s2->w54 = y2;
        if (c->f10 == 0) {
            s2->w4 = 4;
            s2->w6 = (s2->b58 << 4) + 0x10;
        } else if (c->f10 == 1) {
            s2->w4 = 6;
            s2->w6 = (s2->b58 << 4) + 0xf;
        } else if (c->f10 == 2) {
            s2->w4 = 6;
            s2->w6 = (s2->b58 << 4) + 0xf;
        }
        s2->w8 = 300;
        s2->w10 = w2;
        s2->w14 = hs2;
        s2->h18 = 0x7fff;
        s2->h1a = 0x7fff;
        s2->h1c = 0x7fff;
        s2->h1e = 0x7fff;
        s2->b20 = 0x1f;
        if ((r2 ? r2->w : 0) + 0xc > ret) ret = (r2 ? r2->w : 0) + 0xc;
    }
    return ret;
}
