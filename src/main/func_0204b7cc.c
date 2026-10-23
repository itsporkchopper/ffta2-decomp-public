#include "types.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 pad11;
    u16 f12;
} S;

typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 pad7[9];
    u8 b10;
    u8 b11;
    u16 h12;
    u8 pad14[0x38 - 0x14];
    u32 w38;
} T;

typedef struct {
    u16 h0, h2, h4, h6;
} R;

typedef struct {
    u32 pad0;
    u8 b4;
} G;

extern s32 data_021299c4[];
extern s32 data_021299bc[];
extern const u8 data_0211c380[];
extern const u8 data_0211c338[];
extern const u8 data_0211c354[];
extern G data_02129998;
extern T *func_020a370c(const void *p);
extern R *func_020a38e8(T *t, s32 i);
extern s32 func_020a37dc(T *t, s32 z);

#pragma opt_lifetimes off
void func_0204b7cc(S *s0)
{
    u32 fmt;
    S *s = s0;
    s32 pw;
    s16 x0, x1, y0, y1;
    u32 a11;
    s32 idx;
    s32 py;
    u32 a9;
    u32 tex;
    T *t;
    s32 id;
    u32 sz;
    R *r;
    s32 ph;
    u32 sza;
    u32 szb;
    s32 px;

    switch (s->f0) {
    case 10:
    case 11:
        idx = s->f0 - 10;
        tex = data_021299c4[idx];
        sz = data_021299bc[idx];
        a11 = 1;
        py = 0;
        ph = 0x10;
        a9 = 1;
        px = 0;
        pw = 0x10;
        fmt = 3;
        break;
    default:
        t = func_020a370c(data_0211c380);
        id = s->f0;
        if (id >= 0x19 && id <= 0x1b) {
            data_02129998.b4++;
            if (data_02129998.b4 == 0xf0) {
                data_02129998.b4 = 0;
            }
            r = func_020a38e8(t, data_0211c338[(u8)(s->f0 + ((s32)((u32)data_02129998.b4 >> 3) % 3))]);
        } else {
            r = func_020a38e8(t, data_0211c338[id]);
        }
        szb = t->h12;
        sza = data_0211c354[s->f0];
        fmt = t->b6;
        a11 = t->b10;
        a9 = t->b11;
        tex = t->w38;
        sz = sza * szb + func_020a37dc(t, 0);
        px = r ? r->h0 : 0;
        py = r ? r->h2 : 0;
        pw = (r ? r->h4 : 0) & 0xff;
        ph = (r ? r->h6 : 0) & 0xff;
        break;
    }
    *(vu32 *)0x40004a8 = (tex >> 3) | (fmt << 26) | 0x40000000 | (a11 << 20) | (a9 << 23) | 0x20000000;
    *(vu32 *)0x40004ac = sz >> (4 - (fmt == 2));
    *(vu32 *)0x40004a4 = 0x1f0000c0 | (s->f10 << 16);
    *(vu32 *)0x4000444 = 0;
    {
        s32 l4 = s->f4;
        s32 l8 = s->f8;
        s32 lc = s->fc;
        *(vu32 *)0x4000470 = l4;
        *(vu32 *)0x4000470 = l8;
        *(vu32 *)0x4000470 = lc;
    }
    *(vu32 *)0x4000480 = s->f12;
    *(vu32 *)0x4000500 = 1;
    x0 = px << 4;
    y1 = (py + ph) << 4;
    y0 = py << 4;
    x1 = (px + pw) << 4;
    *(vu32 *)0x4000488 = (u16)x0 | ((u16)y0 << 16);
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x4000488 = (u16)x0 | ((u16)y1 << 16);
    *(vu32 *)0x400048c = (u16)ph << 16;
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x4000488 = (u16)x1 | ((u16)y1 << 16);
    *(vu32 *)0x400048c = ((u16)ph << 16) | (u16)pw;
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x4000488 = (u16)x1 | ((u16)y0 << 16);
    *(vu32 *)0x400048c = (u16)pw;
    *(vu32 *)0x400048c = 0;
    *(vu32 *)0x4000504 = 0;
    *(vu32 *)0x4000448 = 1;
}
