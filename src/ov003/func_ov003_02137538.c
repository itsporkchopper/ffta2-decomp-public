#include "types.h"
#pragma opt_strength_reduction off

typedef struct G {
    u8 pad0[0xe0];
    u8 *fe0;
    u8 pad1[0x836c - 0xe4];
    void *f836c;
    u8 *f8370;
    u8 b8374;
} G;
typedef struct Self {
    void *pad[3];
    void (*wait)(s32);
} Self;
typedef struct Ent {
    u8 pad0[4]; s8 b4; u8 pad5[3];
    s32 f8;
    u8 padc[4];
    s8 data[0x800];
} Ent;
typedef struct Hd {
    u16 h0, h2, h4;
    u8 b6, b7;
} Hd;

extern G *data_ov003_0213f0a0;
extern u8 data_ov003_0213ee5c[];
extern void func_02009594(void *, u32, u32);
extern void *func_020a4120(void *, void *, void *, s32);
extern u32 func_020a3828(void *, void *, s32);
extern s32 func_020a3ef4(void);
extern void func_020a362c(void *, void *);
extern void func_020a36ac(void *, void *, s32, u32);
extern s32 func_020a34f8(void *, s32);

void func_ov003_02137538(s32 idx, Self *self)
{
    Hd s;
    G *g;
    Ent *e;
    s32 off;
    s32 i, j, k;
    s32 one;
    void *h;
    u32 r;
    s8 *src;

    g = data_ov003_0213f0a0;
    e = (Ent *)(g->fe0 + idx * 0x810);
    s.h0 = 0;
    s.h2 = 0x20;
    s.h4 = 0x30;
    s.b6 = e->b4;
    src = e->data;
    s.b7 = 1;
    off = e->f8;
    func_02009594(g->f8370, 0, 0x600);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    k = j + i * 0x20;
    data_ov003_0213f0a0->f8370[k] = src[k];
    j++;
c2:
    if (j < 0x20) goto b2;
    i++;
c1:
    if (i < s.h4) goto b1;
    if (data_ov003_0213f0a0->f836c == 0) {
        h = func_020a4120(&s, data_ov003_0213f0a0->f8370, data_ov003_0213ee5c, 3);
        r = func_020a3828(h, src + off, 0x200) & 0xff;
        one = 1;
        for (;;) {
            if (func_020a3ef4() != 0) break;
            self->wait(one);
        }
        data_ov003_0213f0a0->f836c = h;
        data_ov003_0213f0a0->b8374 = r;
        return;
    }
    func_020a362c(data_ov003_0213f0a0->f836c, data_ov003_0213f0a0->f8370);
    func_020a36ac(data_ov003_0213f0a0->f836c, src + off, 0x200, data_ov003_0213f0a0->b8374);
    one = 1;
    j = 0;
    for (;;) {
        if (func_020a34f8(data_ov003_0213f0a0->f836c, j) != 0) break;
        self->wait(one);
    }
}
