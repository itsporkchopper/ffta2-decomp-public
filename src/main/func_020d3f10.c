#include "types.h"

typedef struct { u32 f0 : 1; u32 f1 : 1; s32 f2 : 1; } Fl;
typedef struct { u8 t; u8 b1; union { s16 h[7]; u16 u[7]; }; } Cmd;
typedef struct { u8 id; u8 pad[0xb]; } Ec_;

typedef struct Ec {
    u8 id; u8 p1; s16 h2; s16 h4, h6, h8, ha;
} Ec;

typedef struct Er {
    u32 flags;
    s16 h4, h6, h8, ha;
    u8 sub0c[0x16];
    u8 sub22[0x16];
    s16 h38, h3a, h3c, h3e; u16 h40, h42, h44, h46, h48, h4a;
} Er;

typedef struct Ee {
    u8 id; u8 b1; u8 b2; u8 f3 : 5; u8 m3 : 3;
    s16 h4, h6, h8, ha, hc, he, h10, h12, h14, h16;
    u16 h18, h1a;
    u16 k[4];
    s16 h24, h26;
    Er *p28;
} Ee;

typedef struct Sp { u8 p[4]; u16 h4, h6; } Sp;

typedef struct S {
    u8 p0[4];
    s16 h4, h6, h8, ha;
    u8 pc[4];
    s16 h10, h12, h14, h16;
    u8 p18[0x20];
    u8 f38, f39, f3a, f3b, f3c, f3d, f3e, f3f;
    u32 flags;
    u8 p44[2];
    u8 f46, f47, f48, p49;
    u16 k[8];
    u16 v[8];
    Er *p6c;
    void *p70;
    Ee *p74;
    Er *p78;
    Ec *p7c;
} S;

extern const char data_0211db8c[];
extern u32 func_020d3bf4(void *rd, Cmd *c);
extern Ee *func_020d3d74(S *s, u32 id);
extern Ec *func_020d3dac(S *s, u32 id);
extern Ec *func_020d3de4(S *s, u32 id);
extern Er *func_020d3ed4(S *s, Ee *e);
extern Er *func_020d3d48(u8 *buf);
extern void func_02006be8(u8 *, const char *, u32);
extern void *func_0201f134(s32, s32, s32, s32);
extern void func_02009594(void *, s32, s32);
extern void func_0201ebc8(void *p, s32 a, s32 b, s32 c, s32 d);
extern Sp *func_020a38e8(void *, u32);

u32 func_020d3f10(S *s, void *rd)
{
    Cmd c;
    u8 buf[0x40];
    Ee *e = 0;
    Er *r;
    Sp *sp;
    Ec *ec;
    s32 i;
    s32 n;

    if (func_020d3bf4(rd, &c) != 0) {
        return 1;
    }
    switch (c.t) {
    case 5: case 6: case 7: case 8: case 9:
    case 10: case 11: case 12: case 13:
        e = func_020d3d74(s, c.b1);
        if (e == 0) {
            return 0;
        }
    }
    switch (c.t) {
    case 0:
        s->f46 = c.b1;
        s->h4 = c.h[0] + 0x200;
        s->h6 = c.h[1] + 0x100;
        s->h8 = c.h[2] + 0x200;
        s->ha = c.h[3] + 0x100;
        if (((Fl *)&s->flags)->f2 == 0) {
            s->h10 = s->h4;
            s->h12 = s->h6;
            s->h14 = s->h8;
            s->h16 = s->ha;
        }
        break;
    case 1:
        if (s->f38 == 0xff) {
            u32 id = c.b1;
            s->f38 = id;
            func_02006be8(buf, data_0211db8c, id);
            s->p6c = func_020d3d48(buf);
            if (s->p6c != 0) {
                ((Fl *)&s->flags)->f0 = 1;
            }
        }
        break;
    case 2:
        s->f39 = c.b1;
        break;
    case 3:
        s->f3b = c.b1;
        s->f3d = ((u8 *)c.h)[0];
        s->f3f = ((u8 *)c.h)[1];
        {
            s32 a = s->f3b * 0x2c;
            s32 b = s->f3d * 0x4c;
            s32 d = s->f3f * 0xc;
            s32 t = d + (a + b);
            void *p = func_0201f134(6, t >= 0 ? t : -t, 5, 1);
            Ec *q;
            Er *w;
            func_02009594(p, 0, t);
            s->p74 = (Ee *)p;
            s->p78 = w = (Er *)((u8 *)p + a);
            s->p7c = q = (Ec *)((u8 *)w + b);
            i = 0;
            goto c0;
        b0:
            q->h4 = s->h4;
            q->h6 = s->h6;
            q->h8 = s->h8;
            q->ha = s->ha;
            i++;
            q++;
        c0:
            if (i < s->f3f) goto b0;
        }
        break;
    case 4:
        sp = 0;
        if (s->f3a >= s->f3b) {
            break;
        }
        if (func_020d3d74(s, c.b1) != 0) {
            break;
        }
        ec = func_020d3dac(s, ((u8 *)c.h)[1]);
        if (ec == 0) {
            ec = func_020d3de4(s, ((u8 *)c.h)[1]);
            if (ec == 0) {
                break;
            }
        }
        e = &s->p74[s->f3a];
        e->id = c.b1;
        e->b1 = ((u8 *)c.h)[1];
        e->b2 = ((u8 *)c.h)[0];
        if (s->p70 != 0) {
            sp = func_020a38e8(s->p70, e->b2);
        }
        if (sp == 0) {
            break;
        }
        e->h18 = (sp != 0) ? sp->h4 : 0;
        e->h1a = (sp != 0) ? sp->h6 : 0;
        e->h4 = 0;
        e->h6 = 0;
        switch (s->f47) {
        case 0:
            e->h8 = -e->h18 / 2;
            e->ha = -e->h1a / 2;
            break;
        case 1:
        default:
            e->h8 = 0;
            e->ha = 0;
        }
        e->hc = e->h8;
        e->he = e->ha + e->h1a;
        e->h10 = e->h8 + e->h18;
        e->h12 = e->ha + e->h1a;
        e->h14 = e->h8 + e->h18;
        e->h16 = e->ha;
        i = 0;
        goto c4;
    b4:
        e->k[i] = 0x7fff;
        i++;
    c4:
        if (i < 4) goto b4;
        e->f3 = 0x1f;
        e->m3 = s->f47;
        e->h24 = 0x1000;
        e->h26 = 0x1000;
        e->p28 = 0;
        s->f3a = s->f3a + 1;
        break;
    case 5:
        if (s->f46 == 0) {
            e->h4 = s->h4 + c.h[0];
            e->h6 = s->h6 + c.h[1];
        } else {
            e->h4 = c.h[0] + 0x200;
            e->h6 = c.h[1] + 0x100;
        }
        break;
    case 6:
        i = 0;
        goto c6;
    b6:
        e->k[i] = ((volatile Cmd *)&c)->u[0];
        i++;
    c6:
        if (i < 4) goto b6;
        break;
    case 7:
        i = 0;
        goto c7;
    b7:
        e->k[i] = *(u16 *)((u8 *)&c + 2 + i * 2);
        i++;
    c7:
        if (i < 4) goto b7;
        break;
    case 8:
        e->f3 = ((u8 *)c.h)[0];
        break;
    case 9:
        e->h24 = c.h[0];
        e->h26 = c.h[0];
        break;
    case 10:
        e->h24 = c.h[0];
        e->h26 = c.h[1];
        break;
    case 11:
        r = func_020d3ed4(s, e);
        if (r == 0) {
            break;
        }
        r->h4 = c.h[0];
        r->h6 = c.h[1];
        r->h8 = c.u[2];
        r->ha = 0x1000 / ((e->h10 - e->h8) / 2);
        func_0201ebc8(r->sub0c, e->h4, 0, (s16)(e->h4 + r->h4), r->h8);
        func_0201ebc8(r->sub22, e->h6, 0, (s16)(e->h6 + r->h6), r->h8);
        ((Fl *)&r->flags)->f0 = 1;
        e->p28 = r;
        break;
    case 12:
        r = func_020d3ed4(s, e);
        if (r == 0) {
            break;
        }
        r->h38 = c.h[0];
        r->h3a = c.h[1];
        r->h40 = c.u[2];
        r->h42 = 0;
        r->h48 = 0x100;
        r->h3c = c.h[0];
        r->h3e = c.h[1];
        r->h4a = 0x100;
        r->h44 = c.u[2];
        r->h46 = 0;
        r->h4a = 0x100;
        r->flags |= 2;
        e->p28 = r;
        break;
    case 13:
        r = func_020d3ed4(s, e);
        if (r == 0) {
            break;
        }
        r->h38 = c.h[0];
        r->h3a = c.h[1];
        r->h40 = c.u[2];
        r->h42 = 0;
        r->h48 = 0x100;
        r->h3c = c.h[3];
        r->h3e = c.h[4];
        r->h44 = c.u[5];
        r->h46 = 0;
        r->h4a = 0x100;
        r->flags |= 2;
        e->p28 = r;
        break;
    case 14:
        ec = func_020d3dac(s, c.b1);
        if (ec == 0) {
            ec = func_020d3de4(s, c.b1);
            if (ec == 0) {
                break;
            }
        }
        {
            s32 hv;
            s32 k;
            s32 a;
            s32 b;
            s32 d;
            s32 f;
            s32 x4;
            s32 x8;
            s32 x6;
            s32 xa;
            hv = c.h[0];
            xa = s->ha;
            ec->h2 = hv;
            x8 = s->h8;
            f = xa - 0x100;
            x4 = s->h4;
            x6 = s->h6;
            a = 0x200 - x4;
            b = x8 - 0x200;
            d = 0x100 - x6;
            k = 100 - hv;
            ec->h4 = 0x200 - (a + a * k / 100);
            ec->h8 = b + b * k / 100 + 0x200;
            ec->h6 = 0x100 - (d + d * k / 100);
            ec->ha = f + f * k / 100 + 0x100;
        }
        break;
    case 15:
        s->h10 = c.h[0] + 0x200;
        s->h12 = c.h[1] + 0x100;
        s->h14 = c.h[2] + 0x200;
        s->h16 = c.h[3] + 0x100;
        s->flags |= 4;
        break;
    case 16:
        {
            u32 v = c.u[0];
            i = 0;
            goto c1;
        b1:
            if (v == s->k[i]) goto x1;
            i++;
        c1:
            n = s->f48;
            if (i < n) goto b1;
        x1:
            if (i < n) {
                s->v[i] = c.u[1];
                break;
            }
            if (n >= 8) {
                break;
            }
            i = 0;
            goto c2;
        b2:
            if (v < s->k[i]) goto x2;
            i++;
        c2:
            if (i < n) goto b2;
        x2:
            {
                s32 j = i;
                i = n - 1;
                goto c3;
            b3:
                s->k[i + 1] = s->k[i];
                s->v[i + 1] = s->v[i];
                i--;
            c3:
                if (i >= j) goto b3;
                s->k[j] = c.u[0];
                s->v[j] = c.u[1];
                s->f48 = s->f48 + 1;
            }
        }
        break;
    case 17:
        s->f47 = c.b1;
        break;
    }
    return 0;
}
