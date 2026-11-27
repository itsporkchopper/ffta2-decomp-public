#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off

extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Text_GetLineWidth(s32 a, s32 b);
extern s32 Text_GetFormattedValueWidth(s32 a);
extern void *Heap_AllocById(s32 a, s32 b);
extern s32 _s32_div_f(s32 a, s32 b);
extern void *TextObject_CreateFromParametersThunk(void *d);
extern s32 TextObject_CountActiveGlyphSlots(void *h);
extern void Obj_RefreshListGlyphUploads(void *s);

typedef struct {
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
} Fl;

typedef struct {
    s16 x;
    s16 y;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    u8 pad[0x148 - 0x14];
    s32 f148;
    void *f14c;
    u8 f150;
    u8 pad1;
    u16 f152;
    u8 pad2[4];
    s32 f158;
    Fl f15c;
} D;

typedef struct {
    u8 f0;
    s32 p[0x80];
    u8 pad[0x204 - 0x204];
} C0;

typedef struct {
    u8 f0;
    u8 pad0[3];
    s32 p[0x80];
    s32 q[0x80];
    s32 f404;
    u16 h[0x40];
    u8 pad1[0x508 - 0x488];
    s32 f508;
    Fl f50c;
} C;

typedef struct {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    u16 w;
    u8 pad1[0x198 - 0x16];
    s32 f198;
    u8 pad2[0x1b0 - 0x19c];
    s32 f1b0;
    u8 pad3[0x20c - 0x1b4];
    s32 f20c;
    u8 pad4[0x264 - 0x210];
    u8 f264;
    u8 pad5[0x274 - 0x265];
    void *a[0x80];
    void *b[0x80];
    u8 pad6[0x67c - 0x674];
    s32 f67c;
    s32 pad680;
    s32 f684;
    s32 f688;
    u8 f68c;
    u8 f68d;
    u8 f68e;
    u8 f68f;
    u8 pad7[8];
    u8 f698;
    u8 f699;
    u8 f69a;
    u8 pad8[0x79c - 0x69b];
    u8 fl[0x80];
    u8 pad9[0x81c - 0x81c];
    s32 *f81c;
} S;

typedef struct {
    u8 a;
    u8 b;
    s16 c;
} P;

void Obj_BuildListTextRows(S *s, C *c, s32 mode, P pp)
{
    D d;
    s32 maxa;
    s32 maxb;
    u8 pa;
    s32 i;
    s32 cc;
    s32 z;
    u32 mw;
    s32 off;
    s32 tmp;
    u32 pb;
    u32 fl;

    maxa = -1;
    cc = pp.c;
    maxb = -1;
    mw = 0;
    pb = pp.b;
    pa = pp.a;
    off = 0;
    if (cc != 0) maxb = cc;
    s->f688 = mw;
    s->f198 = c->f404;
    s->f68c = c->f0;
    off = s->f67c == 2 ? 6 : off;
    i = 0;
    z = i;

    goto c1;
b1:
    {
        u32 w = Text_GetLineWidth(c->p[i], z);
        if (mw < w) mw = w;
    }
    i++;
c1:
    if (i < s->f68c) goto b1;
    i = 0;
    goto c2;
b2:
    {
        z = s->f68e - s->f68f;
        MI_CpuFill8(&d, 0, 0x160);
        d.f150 = 0x1f;
        d.f152 = 0x7fff;
        d.f15c.f0 = 1;
        d.f15c.f3 = c->f50c.f1;
        d.f158 = c->f508;
        if (i >= s->f68e - s->f68f && i <= (s->f68e - s->f68f) + s->f68d) {
            d.f15c.f0 = 1;
        } else {
            d.f15c.f0 = 0;
        }
        d.f8 = 0;
        d.fc = c->p[i];
        d.f148 = s->f198;
        d.f14c = s;
        d.x = s->x + 0x10 + off;
        if (s->f67c == 0) {
            s32 t1;
            s32 t0;
            if (s->f684 == 0) {
                t1 = 2;
                t0 = 0xe;
            } else {
                t1 = 4;
                t0 = 0xd;
            }
            if (s->f1b0 == 0) {
                d.y = s->y + t1 + i * 16 - z * 16;
            } else if (s->f20c == 0 || i < s->f264) {
                d.y = s->y + t0 + i * 16 - z * 16;
            } else {
                d.y = s->y + t0 * 2 + i * 16 - z * 16;
            }
        } else if (s->f67c == 1) {
            if (i == 0) d.y = s->y + 0xe - z * 16;
            else d.y = s->y + 0x12 + i * 16 - z * 16;
        } else if (s->f67c == 2) {
            d.y = s->y + 0x11 + i * 16 - z * 16;
        }
        d.f4 = -300;
        s->a[i] = TextObject_CreateFromParametersThunk(&d);
        tmp = TextObject_CountActiveGlyphSlots(s->a[i]);
        if (maxa < tmp) maxa = tmp;
        if (c->q[i] != 0) {
            d.fc = c->q[i];
            d.f15c.f2 = c->f50c.f0;
            d.f15c.f0 = 1;
            switch (*(s32 *)&mode) {
            case 1:
                d.x = s->x + 0x10 + off + mw + pa;
                break;
            case 2: {
                s32 v;
                if (d.f15c.f2 == 1) v = Text_GetFormattedValueWidth(c->q[i]);
                else v = Text_GetLineWidth(c->q[i], 0);
                if (s->f68d < c->f0) d.x = s->x + s->w - 0x12 - pb - v;
                else d.x = s->x + s->w - 8 - pb - v;
                break;
            }
            }
            s->b[i] = TextObject_CreateFromParametersThunk(&d);
            s->fl[i] |= 2;
            tmp = TextObject_CountActiveGlyphSlots(s->b[i]);
            if (maxb < tmp) maxb = tmp;
        }
        *(u16 *)((u8 *)s + 0x69c + i * 2) = c->h[i];
    }
    i++;
c2:
    if (i < s->f68c) goto b2;
    {
        if (maxa <= 0) maxa = 1;
        z = s->f68d + 2;
        fl = s->f68c > s->f68d;
        pb = maxa << 6;
        i = 0;
        goto l1c;
l1b:
        if (fl || (i != 0 && i != z - 1)) {
            s->f81c[i] = (s32)Heap_AllocById(1, pb);
        }
        i++;
l1c:
        if (i < z) goto l1b;
        if (maxb > 0) {
            i = 0;
            goto l2c;
l2b:
            if (fl || (i != 0 && i != z - 1)) {
                s->f81c[i + z] = (s32)Heap_AllocById(1, (maxb + 1) << 6);
            }
            i++;
l2c:
            if (i < z) goto l2b;
        }
        Obj_RefreshListGlyphUploads(s);
        if (fl == 0) {
            s->f698 = 0;
            return;
        }
        s->f698 = 1;
        s->f69a = _s32_div_f(s->f68d * s->f699, s->f68c);
    }
}
