#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off

typedef struct { s16 x, y; } P;
typedef struct { u8 pad[0x44]; s32 f44; s32 pad48; s32 f4c; } Q;
typedef struct { s16 x, y; s32 pad; } T8;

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
    u8 pad_13c[0x178 - 0x13c];
    void *f178;
    u8 pad_17c[0x184 - 0x17c];
    void *f184;
    u8 pad_188[0x1c0 - 0x188];
    Q *f1c0;
    Q *a1c4[16];
    Q *a204[16];
    u32 pad244[4];
    Q *a254[32];
    s32 n2d4;
} G;

typedef struct {
    u8 pad[0x378];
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

extern G *data_ov003_0213f0a0;
extern const s8 data_ov003_0213ee2c[];

extern s32 func_020d0c50(s32);
extern void func_ov003_02134bc0(s32, s32);
extern void func_ov003_0213ddb0(void);
extern void func_ov003_02134d80(void);
extern void func_ov003_021377d0(void);
extern void func_ov003_021376d8(void);
extern void func_ov003_02134b0c(u16 *, u16 *, u16 *, u32, int);
extern void func_020a3884(void *, u32, void *, u32);
extern u32 func_ov003_02134dfc(s32, s32);
extern void func_ov003_021371ec(void *);
extern void func_ov003_02134248(void);

void func_ov003_02134eb0(Self *self, s32 idx)
{
    s32 mi = data_ov003_0213f0a0->mi;
    P *tp;
    s32 i;
    s32 sx;
    s32 sy;
    s32 sel;
    s32 j;
    s32 ex;

    sx = (s32)(data_ov003_0213f0a0->d8 + 8);
    ex = data_ov003_0213f0a0->ec;
    sel = data_ov003_0213ee2c[mi];
    i = data_ov003_0213f0a0->f0;
    tp = &((P *)sx)[sel];
    data_ov003_0213f0a0->f128 = ((P *)sx)[sel].x << 12;
    data_ov003_0213f0a0->f12c = tp->y << 12;
    func_ov003_02134bc0(func_020d0c50(0x16), idx);
    func_ov003_0213ddb0();
    func_ov003_02134d80();
    sx = data_ov003_0213f0a0->ec;
    sy = data_ov003_0213f0a0->f0;
    data_ov003_0213f0a0->ec = ex;
    data_ov003_0213f0a0->f0 = i;
    data_ov003_0213f0a0->mi = idx;
    func_ov003_021377d0();
    func_ov003_021376d8();
    i = 0;
    goto cond;
body:
    idx = 0x100 - i;
    data_ov003_0213f0a0->f114 = 0.5f + 0.5f * (float)idx / 256.0f;
    data_ov003_0213f0a0->f110 = 1.0f + (float)idx / 256.0f;
    H8(data_ov003_0213f0a0)->f378 = (idx * 31) / 256;
    data_ov003_0213f0a0->f138 = ((idx << 12) / 512) + 0x800;
    data_ov003_0213f0a0->f130 = data_ov003_0213f0a0->f118 + (data_ov003_0213f0a0->f120 << 12);
    data_ov003_0213f0a0->f134 = data_ov003_0213f0a0->f11c + (data_ov003_0213f0a0->f124 << 12);
    data_ov003_0213f0a0->f1c0->f4c = (i * 31) / 256;
    data_ov003_0213f0a0->f1c0->f44 = ((idx << 12) / 256) + 0x1000;
    ((Q *)H8(data_ov003_0213f0a0)->f87c)->f4c = H8(data_ov003_0213f0a0)->f378;
    j = 0;
    goto jc;
jb:
    {
        Q *q = data_ov003_0213f0a0->a1c4[j];
        if (q != 0) {
            q->f44 = data_ov003_0213f0a0->f138;
            q->f4c = H8(data_ov003_0213f0a0)->f378;
        }
        q = data_ov003_0213f0a0->a204[j];
        if (q != 0) {
            q->f44 = data_ov003_0213f0a0->f138;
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
        Q *q = data_ov003_0213f0a0->a254[j];
        j++;
        q->f4c = data_ov003_0213f0a0->f1c0->f4c;
        q->f44 = data_ov003_0213f0a0->f1c0->f44;
    }
kc:
    if (j < data_ov003_0213f0a0->n2d4) goto kb;
    func_ov003_02134b0c(data_ov003_0213f0a0->c8, data_ov003_0213f0a0->c4, (u16 *)data_ov003_0213f0a0, i, 0x40);
    func_ov003_02134b0c(data_ov003_0213f0a0->c8, data_ov003_0213f0a0->c0, (u16 *)data_ov003_0213f0a0 + 0x20, i, 0x40);
    func_ov003_02134b0c(data_ov003_0213f0a0->d0, data_ov003_0213f0a0->cc, (u16 *)data_ov003_0213f0a0 + 0x40, i, 0x40);
    func_020a3884(data_ov003_0213f0a0->f178, data_ov003_0213f0a0->bfd, data_ov003_0213f0a0, 0x40);
    func_020a3884(data_ov003_0213f0a0->f178, data_ov003_0213f0a0->bfc, (u16 *)data_ov003_0213f0a0 + 0x20, 0x40);
    func_020a3884(data_ov003_0213f0a0->f184, data_ov003_0213f0a0->bff, (u16 *)data_ov003_0213f0a0 + 0x40, 0x40);
    func_ov003_02134dfc(sx, sy);
    {
        T8 *b = (T8 *)((u8 *)data_ov003_0213f0a0 + 0x3a0);
        b = (T8 *)((u8 *)b + 0x8000);
        data_ov003_0213f0a0->f118 = (((b[mi].x * 2 - tp->x) << 12) - data_ov003_0213f0a0->ec);
        data_ov003_0213f0a0->f11c = (((b[mi].y * 2 - tp->y) << 12) - data_ov003_0213f0a0->f0);
    }
    self->fn(1);
    i += 8;
cond:
    if (i <= 0x100) goto body;
    ((Q *)H8(data_ov003_0213f0a0)->f87c)->f4c = 0;
    H8(data_ov003_0213f0a0)->f398 = -1;
    H8(data_ov003_0213f0a0)->f39c = 0;
    func_ov003_021371ec(H8(data_ov003_0213f0a0)->f87c);
    H8(data_ov003_0213f0a0)->f87c = 0;
    j = 1;
wl:
    if (func_ov003_02134dfc(sx, sy) != 1) {
        self->fn(j);
        goto wl;
    }
    data_ov003_0213f0a0->mi2 = data_ov003_0213f0a0->mi;
    data_ov003_0213f0a0->f128 = 0;
    data_ov003_0213f0a0->f12c = 0;
    func_ov003_02134248();
}
