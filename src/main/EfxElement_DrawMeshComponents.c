#pragma opt_dead_code off
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u32 w[4]; } V16;
typedef struct { u32 w[16]; } M64;
typedef struct { s32 a, b; } P2;
typedef struct { u8 pad[0x254]; P2 offsets[4]; } OView;
typedef struct { s32 a, b, c; } P3;
typedef struct { u32 f0; u32 f4; s64 f8; } GG;
typedef struct { u8 pad[0x14]; u16 h14; u8 pad2[0x1c - 0x16]; u16 h1c; u8 pad3[0x184 - 0x1e]; s32 *f184; } S;
typedef struct {
    u8 f0[0x10];
    u8 f10[0x24];
    u8 f34[0x44];
    u8 f78[0x10];
    u8 type;
    u8 pad89[6];
    u8 f8f;
    u8 pad90;
    s8 f91;
    u16 h0 : 3; u16 h3 : 1; u16 h4 : 2; u16 h6 : 1; u16 h7 : 1; u16 h8 : 1;
    s32 f94;
    S *f98;
    u8 pad9c[0xd8 - 0x9c];
} E;
typedef struct {
    u8 pad0[0x30]; u8 f30[0x10];
    u8 pad40[0x49 - 0x40]; u8 p49 : 5; u8 f49 : 3;
    u8 f4a_a : 2; u8 f4a_m : 3; u8 pad4a : 3;
    u8 pad4b[0x50 - 0x4b];
    u8 f50[0xe0];
    u8 f130[0x20];
    E e[4];
    u8 pad4b0[1];
    u8 b4b1[0x1f];
    u8 f4d0_0 : 1; u8 f4d0_1 : 1; u8 f4d0_2 : 1; u8 f4d0_3 : 1; u8 f4d0_4 : 1; u8 f4d0_5 : 1; u8 f4d0_6 : 1; u8 f4d0_7 : 1;
    u8 pad4d1[2];
    u8 f4d3_0 : 1; u8 f4d3_1 : 1; u8 pad4d3 : 6;
    u8 pad4d4[0x4e0 - 0x4d4];
    S *slot[0x20];
} Q;
typedef struct { u8 pad[0x4e4]; S *slot[0x20]; } QNext;
typedef struct { u16 h0:3; u16 h3:1; u16 h4:2; u16 h6:1; u16 h7:1; u16 h8:1; u8 pad[0xd8-2]; } H;
typedef struct { u8 pad[0x1e2]; H h[4]; } QH;
typedef struct {
    M64 mat;
    s32 f40;
    s32 f44;
    P2 f48[4];
    P3 f68[4];
    u8 pad98[0xf8 - 0x98];
    u8 a_f8[4];
    u8 a_fc[4];
    s32 a_100[4];
    V16 a_110[4];
    s32 a_150[4];
    u8 a_160[4];
    u8 a_164[4];
    u8 a_168[4];
    u8 a_16c[4];
    u8 a_170[4];
    u8 a_174[4];
    P2 a_178[4];
    s32 a_198[4];
    s32 f1a8;
    s32 f1ac;
    u8 cnt;
    u8 b1_m : 3; u8 b1_3 : 1; u8 b1_4 : 1; u8 b1_5 : 1; u8 b1_6 : 1; u8 b1_7 : 1;
    u8 b2_0 : 1;
    u8 pad1b3;
    s32 f1b4;
    u8 b3_0 : 1; u8 b3_1 : 1;
} T;
extern void EfxElement_InitColorModulation(void *o, void *x, u8 *out);
extern void Color_MultiplyRgbaBytes(void *a, void *b, void *c);
extern s32 Curve_EvaluateColorChannels(void *p, s32 n);
extern s32 Curve_EvaluateChannel(void *p, s32 n);
extern s32 Curve_EvaluateLinearIntegerChannel(void *p, s32 n);
extern u8 *EfxElementResource_GetComponentTextureData(void *a, void *b, void *c, s32 d);
extern s32 Efx_DrawTexturedMeshResource(S *s, T *t, Q *q);
extern GG data_02128b8c;

#define F(T, off) (*(T *)((u8 *)o + (off)))


void EfxElement_DrawMeshComponents(u8 *o)
{
    T t;
    u8 sc[4];
    Q *q;
    H *head;
    s32 i, j, n;
    volatile s32 dead;
    s32 rr;
    GG *g;
    if (o[0] == 0) return;
    q = F(Q *, 0x10);
    if (q->f4a_m == 3 && F(s32, 0x24) == 0) return;
    if (q->slot[0] == 0) return;
    EfxElement_InitColorModulation(o, o + 0x1f8, sc);
    Color_MultiplyRgbaBytes(&t.f40, o + 0x208, sc);
    t.mat = F(M64, 0x20c);
    t.b1_m = q->f4a_m;
    t.b1_3 = q->f4d0_0 | q->f4d0_5;
    t.b1_4 = q->f4d0_1;
    t.b1_5 = q->f4d0_2;
    t.b1_6 = q->f4d0_3;
    t.b1_7 = q->f4d0_6;
    t.b2_0 = q->f4d0_7;
    t.f1a8 = 0;
    i = 0;
    t.f44 = 0;
    t.f1b4 = F(s32, 0x24c);
    t.b3_0 = q->f4d3_0;
    t.b3_1 = q->f4d3_1;
    j = 0;
    t.cnt = 0;
    goto cond;
body:
    {
        if (q->e[i].type == 0) goto next;
        head = (H *)((u8 *)q + 0x1e2);
        t.a_f8[j] = q->e[i].type;
        t.a_16c[j] = head[i].h3;
        t.a_170[j] = q->e[i].f8f;
        switch (q->e[i].type) {
        case 0: goto next;
        case 1: {
            S *p;
            u16 k;
            k = q->f4d0_4;
            if (k != 0) p = q->slot[F(s32, 0x250)];
            else p = q->e[i].f98;
            if (p == 0) goto next;
            k = p->h1c;
            if (k == 0) goto next;
            if (k == 1) {
                if (*p->f184 == 0) goto next;
                t.a_f8[j] = 2;
            } else {
                s32 x;
                for (x = 0; x < k; x++) {
                }
            }
            break;
        }
        case 2:
        case 4:
            if (EfxElementResource_GetComponentTextureData(q->e[i].f0, &t.f68[j], 0, F(s32, 0x28)) == 0) goto next;
            break;
        case 3: {
            u8 *r = EfxElementResource_GetComponentTextureData(q->e[i].f0, &t.f68[j], &t.a_110[j], F(s32, 0x28));
            if (r == 0) goto next;
            t.a_16c[j] |= 2;
            *(s64 *)&t.a_178[j] = *(s64 *)(r + 0x64);
            break;
        }
        case 5:
            break;
        }
        head = (H *)((u8 *)q + 0x1e2);
        t.a_174[j] = head[i].h8;
        t.a_160[j] = head[i].h4;
        t.a_164[j] = q->e[i].f91;
        t.a_150[j] = q->e[i].f94;
        t.a_fc[j] = head[i].h0;
        t.a_168[j] = head[i].h7;
        rr = Curve_EvaluateColorChannels(q->e[i].f34, F(s32, 0x28));
        t.a_100[j] = rr;
        dead = rr;
        t.f48[j].a = Curve_EvaluateChannel(q->e[i].f0, F(s32, 0x28));
        t.f48[j].b = Curve_EvaluateChannel(q->e[i].f10, F(s32, 0x28));
        t.f48[j].a = t.f48[j].a + ((OView *)o)->offsets[i].a;
        t.f48[j].b = t.f48[j].b + ((OView *)o)->offsets[i].b;
        t.a_198[j] = Curve_EvaluateChannel(q->e[i].f78, F(s32, 0x28));
        t.cnt++;
        j++;
    }
next:
    i++;
cond:
    if (i < 4) goto body;
    if (t.cnt == 0) return;
    if (q->f4d0_4 != 0) goto flagged;
    F(s32, 0x250) = 0;
    n = Curve_EvaluateChannel(q->f130, F(s32, 0x28));
    t.f1ac = n;
    if (n <= 0) goto nonpositive;
    F(s32, 0x250) = n;
    if (n >= 0x20) {
        F(s32, 0x250) = 0;
        t.f1ac = 0;
        goto finish;
    }
    if (q->slot[n] == 0) goto noslot;
    if (((QNext *)q)->slot[n] == 0) goto finish;
    if (q->slot[n]->h14 <= ((QNext *)q)->slot[n]->h14) {
        t.f1a8 = q->b4b1[n];
        t.f44 = (s32)((QNext *)q)->slot[F(s32, 0x250)];
    }
    t.f1ac = t.f1ac - F(s32, 0x250);
    goto finish;
noslot:
    F(s32, 0x250) = 0;
    goto finish;
nonpositive:
    F(s32, 0x250) = 0;
    t.f1ac = 0;
    goto finish;
flagged:
    t.f1ac = 0;
finish:
    n = Curve_EvaluateLinearIntegerChannel(q->f30, F(s32, 0x28));
    {
    s64 v = n;
    u32 b = q->f49;
    g = &data_02128b8c;
    ((volatile GG *)g)->f0 = b;
    ((volatile GG *)g)->f8 = v;
    }
    Efx_DrawTexturedMeshResource(q->slot[F(s32, 0x250)], &t, q);
}
