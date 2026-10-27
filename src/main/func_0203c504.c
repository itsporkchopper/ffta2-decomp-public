#include "types.h"
#pragma opt_lifetimes off
typedef struct { s16 x, y, w, h; } Ent;
typedef struct { s32 n; u16 blk; u16 pad; Ent e[1]; } Rec;
typedef struct { u16 id; u16 off; } Te;
typedef struct { u16 kind; u16 cnt; u8 *f4; s32 f8; Te t[1]; } Pk;
typedef struct {
    s32 f64; u8 b68; u8 p68[3]; s32 f6c;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7c;
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8c;
    s32 f90;
    s32 f94;
} D;
typedef struct {
    u8 *base;
    u16 col[4];
    s16 pts[12];
    s32 v[4][3];
    D d;
} L;
extern void func_0203c3dc(s32 p, s32 b, s32 c, s32 d, s32 e, s32 f, u32 flags, u16 ang);
extern s32 func_02047600(s32 a);
extern s32 func_020476b4(s32 a);
extern void func_ov000_01ffb8bc(void *d, s32 a, void *pts, void *col, void *v, s32 h);
void func_0203c504(Pk *p, s32 id, s32 c, s32 d, s16 e, s32 sx, s32 sy, u32 flags, s8 g, s32 h, u8 i, s32 j, s16 *k, u16 l, s16 m, u16 col, s32 n)
{
    s32 dummy_;
    s32 off;
    L s;
    s32 t;
    s32 xo;
    s32 yo;
    s32 cnt;
    s32 zz;
    s16 xb;
    s32 vh;
    vu32 *gx;
    s32 k2;
    Rec *rec;
    s32 idx;
    s32 vw;
    s32 w;
    s16 yb;
    Ent *en;
    s32 ip;
    s32 z;
    if ((flags & 1) == 0 || i == 0) return;
    cnt = p->cnt;
    idx = 0;
    for (;;) {
        if (idx >= cnt) return;
        if (id == ((Te *)((u8 *)p + 0xc))[idx].id) break;
        idx++;
    }
    gx = (vu32 *)0x4000444;
    gx[0] = 0;
    gx[11] = 0;
    gx[11] = 0;
    gx[11] = (u32)n << 7;
    func_0203c3dc(0, c, (s16)((u32)d + (u32)(s32)m), e, sx, sy, flags, l);
    s.col[0] = s.col[1] = s.col[2] = s.col[3] = col;
    switch (p->kind) {
    case 0:
        s.d.f70 = 1;
        s.d.f88 = 0;
        break;
    case 1:
        s.d.f70 = 6;
        s.d.f88 = 0;
        break;
    case 2:
        s.d.f70 = 4;
        s.d.f88 = 1;
        break;
    }
    s.d.f74 = 1;
    s.d.f80 = 3;
    t = 0;
    s.d.f64 = t;
    s.d.b68 = i;
    z = *(volatile s16 *)&e;
    if (flags & 0x40000) t = 1;
    s.d.f90 = s.d.f70;
    k2 = off = 0;
    s.d.f84 = off;
    s.d.f6c = t;
    s.d.f94 = p->f8;
    rec = (Rec *)((u8 *)p + 0xc + ((Te *)((u8 *)p + 0xc))[idx].off);
    s.base = p->f4 + (rec->blk << 4);
    if (rec->n > 0) {
        en = (Ent *)((u8 *)rec + 8);
        do {
            s.d.f8c = (s32)(s.base + off);
            off = (s32)((u32)off + (u32)(en->w * en->h));
            s.d.f78 = func_02047600(en->w);
            s.d.f7c = func_020476b4(en->h);
            w = en->w;
            vw = (s32)((u32)w << 12);
            vh = (s32)((u32)(s32)en->h << 12);
            if (flags & 2) {
                xo = 1 - (en->x + w);
                s.v[0][0] = vw - 0x1000;
                s.v[1][0] = vw - 0x1000;
                s.v[2][0] = -0x1000;
                s.v[3][0] = -0x1000;
            } else {
                xo = en->x;
                s.v[0][0] = 0;
                s.v[1][0] = 0;
                s.v[2][0] = vw;
                s.v[3][0] = vw;
            }
            if (flags & 4) {
                yo = 1 - (en->y + en->h);
                s.v[0][1] = vh - 0x1000;
                s.v[3][1] = vh - 0x1000;
                s.v[1][1] = -0x1000;
                s.v[2][1] = -0x1000;
            } else {
                yo = en->y;
                s.v[1][1] = vh;
                s.v[2][1] = vh;
                s.v[0][1] = 0;
                s.v[3][1] = 0;
            }
            xb = xo + en->w;
            yb = yo + en->h;
            if (j != 0 && k2 > 0) {
                ip = 0;
                switch (k2 - 1) {
                case 0:
                    if (flags & 2) ip = 1;
                    break;
                case 1:
                    if ((flags & 2) == 0) ip = 1;
                    break;
                case 2:
                    ip = (flags & 2) ? 3 : 2;
                    break;
                case 3:
                    ip = (flags & 2) ? 2 : 3;
                    break;
                }
                z = k[ip];
            }
            s.pts[11] = z;
            s.pts[6] = xb;
            s.pts[9] = xb;
            zz = s.pts[11];
            s.pts[0] = (s16)xo;
            s.pts[3] = (s16)xo;
            s.pts[1] = (s16)yo;
            s.pts[10] = (s16)yo;
            s.pts[4] = yb;
            s.pts[7] = yb;
            s.pts[8] = zz;
            s.pts[5] = zz;
            s.pts[2] = zz;
            func_ov000_01ffb8bc(&s.d, 0, s.pts, s.col, s.v, h);
            k2++;
            en++;
        } while (k2 < rec->n);
    }
    *(vu32 *)0x4000448 = 1;
}
