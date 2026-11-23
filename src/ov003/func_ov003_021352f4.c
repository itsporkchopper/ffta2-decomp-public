#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct { s16 x, y; } P;
typedef struct { u16 a; u16 h2; s32 f4; s32 f8; s32 fc; u8 pad[0x44 - 0x10]; s32 f44; s32 pad48; s32 f4c; } Q;
typedef struct { s16 x, y; s32 pad; } T8;
typedef struct { u8 pad[0x24]; s32 f24; u8 pad28[0x30 - 0x28]; } E30;
typedef struct { u8 pad[0x4]; s32 f4; s32 f8; u8 pad2[0x30 - 0xc]; } E30b;

typedef struct {
    u16 pal[96];
    u16 *c0;
    u16 *c4;
    u16 *c8;
    u16 *cc;
    u16 *d0;
    u32 padd4;
    u8 *d8;
    u8 pad_dc[0xec - 0xdc];
    s32 ec;
    s32 f0;
    u8 pad_f4[0xfc - 0xf4];
    u8 bfc;
    u8 bfd;
    u8 bfe;
    u8 bff;
    s16 mi;
    s16 mi2;
    u8 pad_104[0x110 - 0x104];
    float f110;
    float f114;
    s32 f118;
    s32 f11c;
    s32 f120;
    s32 f124;
    s32 f128;
    s32 f12c;
    s32 f130;
    s32 f134;
    s32 f138;
    u8 pad_13c[0x160 - 0x13c];
    s32 f160;
    u8 pad_164[0x178 - 0x164];
    void *f178;
    u8 pad_17c[0x184 - 0x17c];
    void *f184;
    u8 pad_188[0x1bc - 0x188];
    Q *f1bc;
    Q *f1c0;
    Q *a1c4[16];
    Q *a204[16];
    u32 pad244[4];
    Q *a254[32];
    s32 n2d4;
} G;

typedef struct {
    u8 pad[0x360];
    E30 *f360;
    u8 pad_364[0x378 - 0x364];
    s32 f378;
    u8 pad_37c[0x398 - 0x37c];
    s32 f398;
    s32 f39c;
    T8 t3a0[1];
    u8 pad_3a8[0x87c - 0x3a8];
    void *f87c;
} H;

#define H8(g) ((H *)((u8 *)(g) + 0x8000))

typedef struct {
    u8 pad[0xc];
    void (*fn)(s32);
} Self;

extern G *(data_ov003_0213f0a0);
extern const s8 (data_ov003_0213ee2c[]);

extern s32 func_020b1cfc(s32, s32, void *, s32);
extern void func_020b25c8(s32);
extern void func_ov003_02136128(void);
extern void func_ov003_02134b0c(u16 *, u16 *, u16 *, u32, int);
extern void func_020a3884(void *, u32, void *, u32);
extern void func_ov003_021377d0(void);

void func_ov003_021352f4(Self *self, s32 flag, P *tbl, s32 idx)
{
    s32 mi;
    s32 sel;
    P *t;
    P *tp;
    T8 *b;
    T8 *e;
    s32 ex0;
    s32 v14;
    s32 v10;
    s32 i;
    s32 a11;
    s32 ey0;
    s32 a6;
    s32 a7;
    s32 a8;
    Q *q0;
    s32 w;
    s32 j;
    s32 tbl_x;
    s32 o4;

    data_ov003_0213f0a0->f160 = func_020b1cfc(0, 0x7c, func_ov003_02136128, 0);
    func_020b25c8(data_ov003_0213f0a0->f160);
    mi = data_ov003_0213f0a0->mi;
    b = (T8 *)((u8 *)data_ov003_0213f0a0 + 0x3a0);
    e = (T8 *)((u8 *)b + 0x8000) + mi;
    t = (P *)(data_ov003_0213f0a0->d8 + 8);
    sel = data_ov003_0213ee2c[mi];
    tp = &t[sel];
    data_ov003_0213f0a0->f128 = (s32)((u32)t[sel].x << 12);
    data_ov003_0213f0a0->f12c = (s32)((u32)tp->y << 12);
    data_ov003_0213f0a0->f120 = (t[sel].x - e->x) * 2;
    data_ov003_0213f0a0->f124 = (tp->y - e->y) * 2;
    v10 = (s32)((u32)(tp->y - 0x4a) << 12);
    ey0 = data_ov003_0213f0a0->f0;
    q0 = data_ov003_0213f0a0->a1c4[0];
    a7 = (s32)(((u32)(e->x * 2 - t[sel].x) << 12) - (u32)data_ov003_0213f0a0->ec);
    o4 = idx * 4;
    v14 = (s32)((u32)(t[sel].x - 0x80) << 12);
    ex0 = data_ov003_0213f0a0->ec;
    a8 = (s32)(((u32)(e->y * 2 - tp->y) << 12) - (u32)data_ov003_0213f0a0->f0);
    tbl_x = *(s16 *)((u8 *)tbl + o4);
    a6 = (s32)((0x4au - (u32)data_ov003_0213f0a0->f124) << 12);
    a11 = (s32)((0x80u - (u32)data_ov003_0213f0a0->f120) << 12);
    q0->f4 = (s32)((u32)tbl_x << 12);
    q0->f8 = (s32)((u32)*(s16 *)((u8 *)tbl + o4 + 2) << 12);
    q0->pad48 = H8(data_ov003_0213f0a0)->f360[idx].f24;
    if (flag == 0) i = 0x100; else i = 0;
    H8(data_ov003_0213f0a0)->f39c = 1;
    goto cond;
body:
    w = 0x100 - i;
    data_ov003_0213f0a0->ec = (v14 * i + ex0 * w) / 256;
    data_ov003_0213f0a0->f0 = (v10 * i + ey0 * w) / 256;
    data_ov003_0213f0a0->f118 = (a11 * i + a7 * w) / 256;
    data_ov003_0213f0a0->f11c = (a6 * i + a8 * w) / 256;
    data_ov003_0213f0a0->f114 = 0.5f + 0.5f * (float)i / 256.0f;
    data_ov003_0213f0a0->f110 = 1.0f + (float)i / 256.0f;
    H8(data_ov003_0213f0a0)->f378 = (i * 31) / 256;
    ((Q *)H8(data_ov003_0213f0a0)->f87c)->f4c = H8(data_ov003_0213f0a0)->f378;
    q0->f44 = ((i << 12) / 512) + 0x800;
    data_ov003_0213f0a0->f1c0->f4c = 0x1f - (i * 0x3e) / 256;
    if (data_ov003_0213f0a0->f1c0->f4c < 0) data_ov003_0213f0a0->f1c0->f4c = 0;
    data_ov003_0213f0a0->f1c0->f44 = ((i << 12) / 256) + 0x1000;
    data_ov003_0213f0a0->f130 = (s32)((u32)data_ov003_0213f0a0->f118 + ((u32)data_ov003_0213f0a0->f120 << 12));
    data_ov003_0213f0a0->f134 = (s32)((u32)data_ov003_0213f0a0->f11c + ((u32)data_ov003_0213f0a0->f124 << 12));
    data_ov003_0213f0a0->f138 = q0->f44;
    j = 0;
    goto jc;
jb:
    {
        Q *q = data_ov003_0213f0a0->a1c4[j];
        if (q != 0) {
            q->f44 = q0->f44;
            q->f4c = H8(data_ov003_0213f0a0)->f378;
        }
        q = data_ov003_0213f0a0->a204[j];
        if (q != 0) {
            q->f44 = q0->f44;
            q->f4c = H8(data_ov003_0213f0a0)->f378;
        }
    }
    j++;
jc:
    if (j < 0x10) goto jb;
    j = 0;
    goto kc;
kb:
    {
        G *fresh_g = *(G *volatile *)&data_ov003_0213f0a0;
        Q *q = fresh_g->a254[j];
        j++;
        q->f4c = fresh_g->f1c0->f4c;
        q->f44 = data_ov003_0213f0a0->f1c0->f44;
    }
kc:
    if (j < data_ov003_0213f0a0->n2d4) goto kb;
    func_ov003_02134b0c(data_ov003_0213f0a0->c4, data_ov003_0213f0a0->c8, (u16 *)data_ov003_0213f0a0, i, 0x40);
    func_ov003_02134b0c(data_ov003_0213f0a0->c0, data_ov003_0213f0a0->c8, (u16 *)data_ov003_0213f0a0 + 0x20, i, 0x40);
    func_ov003_02134b0c(data_ov003_0213f0a0->cc, data_ov003_0213f0a0->d0, (u16 *)data_ov003_0213f0a0 + 0x40, i, 0x40);
    func_020a3884(data_ov003_0213f0a0->f178, data_ov003_0213f0a0->bfd, data_ov003_0213f0a0, 0x40);
    func_020a3884(data_ov003_0213f0a0->f178, data_ov003_0213f0a0->bfc, (u16 *)data_ov003_0213f0a0 + 0x20, 0x40);
    func_020a3884(data_ov003_0213f0a0->f184, data_ov003_0213f0a0->bff, (u16 *)data_ov003_0213f0a0 + 0x40, 0x40);
    if (flag != 0) self->fn(1);
    i += 8;
cond:
    if (i <= 0x100) goto body;
    {
        s32 o = (s32)((u32)idx * 0x30u);
        G *gg = data_ov003_0213f0a0;
        E30b *el = (E30b *)((u8 *)H8(gg)->f360 + o);
        gg->f1bc->f4 = (s32)((u32)el->f4 << 12);
        gg = data_ov003_0213f0a0;
        el = (E30b *)((u8 *)H8(gg)->f360 + o);
        gg->f1bc->f8 = (s32)((u32)el->f8 << 12);
        data_ov003_0213f0a0->f1bc->fc = 0;
        data_ov003_0213f0a0->f1bc->h2 = 1;
        ((Q *)H8(data_ov003_0213f0a0)->f87c)->f4c = 0x1f;
        func_ov003_021377d0();
        data_ov003_0213f0a0->f128 = 0;
        data_ov003_0213f0a0->f12c = 0;
    }
}
