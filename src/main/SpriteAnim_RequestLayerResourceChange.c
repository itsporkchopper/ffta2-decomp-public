#include "types.h"

extern BOOL SpriteResource_HasAnimationLayer(void *c, u32 a, u32 b, s32 i, s32 j);
extern void SpriteResource_ReleaseAnimation(void *c, s32 v);
extern void SpriteResource_RequestAnimation(void *c, u32 a, u32 b, u32 c3, u32 d);

typedef struct {
    u8 pad[0x5fa0];
    void *fa0;
} G;

typedef struct {
    u8 b[0x44];
} Slot;

typedef struct { u8 pad[0x28]; u16 h28; u8 b2a; u8 b2b; u16 h2c; u16 h2e; u8 b30; u8 p31; u16 h32; u16 h34; u8 pad36[0x44 - 0x36]; } Sl;
typedef struct {
    u8 pad[0x10];
    s32 tab[2][4];
    Sl sl[4];
    s16 f140;
    u8 pad3[2];
    u32 f144;
} E;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off


u32 SpriteAnim_RequestLayerResourceChange(G *g, E *e, u8 x, u16 a, u16 b, u32 c, u32 d)
{
    u32 all;
    u32 j;
    u8 *s;
    s32 v;
    u32 i;

    all = 1;
    i = 0;
    goto l1;
b1:
    if (SpriteResource_HasAnimationLayer(g->fa0, a, b, 0, i)) {
        if (a != *(u16 *)((u8 *)e + i * 0x44u + 0x5c)) {
            all = 0;
        }
    }
    i++;
l1:
    if (i < 4) goto b1;
    if (all != 0) return 1;
    i = 0;
    if ((e->f144 & 0x20000000) == 0) {
        goto o2;
    b2o:
        j = 0;
        goto i2;
    b2i:
        if (SpriteResource_HasAnimationLayer(g->fa0, a, b, i, j)) {
            v = e->tab[i][j];
            if (v != -1) {
                if (v == 0) {
                    e->f144 &= ~0x1000;
                    return 0;
                }
            }
        }
        j++;
    i2:
        if (j < 4) goto b2i;
        i++;
    o2:
        if (i < 2) goto b2o;
        i = 0;
        goto o3;
    b3o:
        j = 0;
        goto i3;
    b3i:
        if (SpriteResource_HasAnimationLayer(g->fa0, a, b, i, j)) {
            v = e->tab[i][j];
            if (v != -1) {
                SpriteResource_ReleaseAnimation(g->fa0, v);
            }
            e->tab[i][j] = 0;
        }
        j++;
    i3:
        if (j < 4) goto b3i;
        i++;
    o3:
        if (i < 2) goto b3o;
    } else {
        i = 0;
        goto o4;
    b4:
        v = e->tab[i][x];
        if (v != -1) {
            SpriteResource_ReleaseAnimation(g->fa0, v);
        }
        e->tab[i][x] = 0;
        i++;
    o4:
        if (i < 2) goto b4;
    }
    all = 0;
    if ((e->f144 & 0x20000000) == 0) {
        i = 0;
        goto o5;
    b5:
        if (SpriteResource_HasAnimationLayer(g->fa0, a, b, 0, i)) {
            s = (u8 *)e + i * 0x44u;
            *(u16 *)(s + 0x58) = 0xffff;
            s[0x5a] = 0xff;
            s[0x5b] = 0;
            *(u16 *)(s + 0x5c) = a;
            *(u16 *)(s + 0x5e) = b;
            s[0x60] = 0;
            *(u16 *)(s + 0x62) = 0;
            *(u16 *)(s + 0x64) = 0;
            e->f144 |= 0x10000;
            all = i + 1;
        }
        i++;
    o5:
        if (i < 4) goto b5;
    } else {
        e->sl[x].h28 = 0xffff;
        e->sl[x].b2a = 0xff;
        e->sl[x].b2b = all;
        e->sl[x].h2c = a;
        e->sl[x].h2e = b;
        e->sl[x].b30 = all;
        e->sl[x].h32 = all;
        e->sl[x].h34 = all;
        all = x + 1;
        e->f144 |= 0x10000;
    }
    if (e->f140 < (s32)all) {
        e->f140 = (u8)all;
    }
    SpriteResource_RequestAnimation(g->fa0, a, b, c, d);
    return 1;
}
