#include "types.h"
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u8 pad[0xc]; s32 f0c; } G;
extern G *gMapControl;
extern void Graphics_QueueVertexColoredTexturedQuad(void *, s32, s32, void *, void *, void *, s32);

typedef struct {
    u8 b0; u8 pad1[3]; u32 f4; u32 f8; u32 fc;
} Opt;

typedef struct {
    u8 pad0[4]; u8 f4; u8 pad5[7];
    u32 f0c, f10, f14, f18, f1c, f20, f24, f28, f2c, f30;
} P;

typedef struct { u16 a, b, c; } T6;
typedef struct { s32 x, y, z; } T12;
typedef struct {
    T6 h[4];
    u16 g[4];
    T12 v[4];
} A;

void Map_SubmitLayerQuad(A *a, P *p, s32 x, s32 y, Opt *o)
{
    s32 ip;
    s32 i;
    u32 hc;
    if (p != 0) {
        ip = 1;
        if (o != 0) {
            p->f4 = o->b0;
            ip = o->f4;
        }
        if ((gMapControl->f0c << 21) >> 31 == 0) {
            Graphics_QueueVertexColoredTexturedQuad(p, x, y, a, (u8 *)a + 0x18, (u8 *)a + 0x20, ip);
            return;
        }
        *(vu32 *)0x40004a8 = (p->f28 >> 3) | (p->f0c << 26) | (p->f10 << 30) | (p->f14 << 20)
            | (p->f18 << 23) | (p->f1c << 16) | (p->f20 << 18) | (p->f24 << 29);
        *(vu32 *)0x40004ac = p->f30 >> (4 - (p->f2c == 2));
        if (o != 0) {
            *(vu32 *)0x40004a4 = o->fc | (o->f8 << 4 | 0xc0) | (ip << 24) | (o->b0 << 16);
        }
        *(vu32 *)0x4000500 = 1;
        i = 0;
        goto cond1;
    body1:
        *(vu32 *)0x4000480 = a->g[i];
        { s16 h = a->v[i].y >> 8; s16 l = a->v[i].x >> 8; *(vu32 *)0x4000488 = (u16)l | ((u32)(u16)h << 16); }
        hc = a->h[i].c;
        *(vu32 *)0x400048c = a->h[i].a | (a->h[i].b << 16);
        *(vu32 *)0x400048c = hc;
        i++;
    cond1:
        if (i < 4) goto body1;
        *(vu32 *)0x4000504 = 0;
    } else {
        if (o != 0) {
            *(vu32 *)0x40004a4 = o->fc | (o->f8 << 4 | 0xc0) | (o->f4 << 24) | (o->b0 << 16);
        }
        *(vu32 *)0x4000500 = 1;
        i = 0;
        goto cond2;
    body2:
        *(vu32 *)0x4000480 = a->g[i];
        { s16 h = a->v[i].y >> 8; s16 l = a->v[i].x >> 8; *(vu32 *)0x4000488 = (u16)l | ((u32)(u16)h << 16); }
        hc = a->h[i].c;
        *(vu32 *)0x400048c = a->h[i].a | (a->h[i].b << 16);
        *(vu32 *)0x400048c = hc;
        i++;
    cond2:
        if (i < 4) goto body2;
        *(vu32 *)0x4000504 = 0;
    }
}
