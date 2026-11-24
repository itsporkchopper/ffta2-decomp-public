#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
typedef struct { u8 pad0[0x20]; u8 sub[0x203]; u8 b223; u8 pad1[2]; u16 h226; } A;
typedef struct { u8 pad0[0x44]; u8 b44; u8 pad1[4]; u8 b49 : 1; u8 b49_1 : 1; u8 pad2[1]; u8 b4b_0 : 1; u8 b4b_1 : 1; u8 b4b_2 : 1; u8 b4b_3 : 1; } P;
typedef struct { u8 pad0[0xe]; u8 be; u8 bf; u32 f10; } Q0;
typedef struct { u8 pad0[4]; Q0 *f04; u8 pad1[0x50 - 8]; V4 v50; } Q;
typedef struct S {
    u8 pad0[0x10]; u8 *f10; u8 pad1[0x6c - 0x14]; V4 v6c; V4 v7c, v8c, v9c, vac, vbc, vcc;
    u32 fdc, fe0, fe4, fe8; A *fec; u32 f0f0; u8 pad2[0x104 - 0xf4]; Q *f104;
} S;
typedef struct { u8 pad[0xc]; A *f0c; } R;
typedef struct O {
    u8 b0; u8 fl1; u16 h2; S *f04; u8 *f08; A *f0c; P *f10; u8 pad0[0x1c - 0x14]; u32 f1c;
    u32 f20, f24, f28, f2c, f30, f34, f38, f3c;
    V4 v40, v50, v60; u8 pad1[0x90 - 0x70]; V4 v90, va0, vb0, vc0, vd0, ve0, vf0, v100;
    u8 pad2[0x120 - 0x110]; u32 f120, f124, f128; u8 pad3[0x130 - 0x12c];
    u8 b130[0x30]; V4 v160, v170, v180, v190, v1a0;
    s32 f1b0[8]; u32 f1d0; u32 f1d4; u32 f1d8, f1dc, f1e0; u16 h1e4; u16 pad_e6; u32 f1e8;
    S *f1ec; u8 *f1f0; u16 h1f4, h1f6;
} O;
extern void EfxTransform_Create(u16 h, s32 z, O *o, s32 x, s32 a, s32 b);
extern u8 *EfxTransform_Find(void *h, u32 id);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(V4 *a, V4 *b);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern s32 EfxNode_GetSourceTransformId(S *s);
extern void MTX_Identity44_(void *a);
extern s32 func_ov000_01ffed38(void *a, s32 t);
extern void func_020363b0(void *a, void *b, void *c, s32 d);
extern void EfxNode_ProcessActivationSlots(s32 a, void *o);
extern struct { u8 pad[0xc]; s8 b0c; } *data_02128f44;
extern struct { u8 pad[0x34]; u32 f34; } data_0212876c;
extern u8 data_021287a0[];
extern u32 *data_02128b80;
extern struct { u8 pad[0x10]; u32 f10; } *gEfxCurrentNode;

s32 func_02030e0c(O *o, S *s, s32 t)
{
    A *a;
    u8 *r;
    S *q;
    u32 zero;
    s32 i;
    u32 v;
    a = s->fec;
    o->f0c = a;
    if (a == 0) return 0;
    o->f10 = (P *)s->f0f0;
    if (o->f10 == 0) return 0;
    o->f04 = s;
    zero = 0;
    o->f08 = (u8 *)zero;
    o->fl1 &= ~2;
    o->fl1 &= ~4;
    o->v40 = s->v6c;
    o->v90 = s->v7c;
    switch (a->b223) {
    case 2:
        if (o->f10->b4b_3) {
            EfxTransform_Create(o->f0c->h226, 0, o, data_02128f44->b0c, 0, 0);
            o->f08 = EfxTransform_Find((void *)(u16)(u32)o, o->f0c->h226);
        } else {
            o->f08 = EfxTransform_Find(s->f10, o->f0c->h226);
        }
        if (o->f08 != 0) {
            Mtx_SetCurrent(o->f08);
            Mtx_TransformPoint(&o->v40, &o->v50);
        }
        break;
    case 6:
        r = EfxTransform_Find(s->f10, o->f0c->h226);
        o->f08 = r;
        if (r != 0) {
            MI_CpuCopy8(r, o->b130, 0x80);
            o->f08 = o->b130;
            Mtx_SetCurrent(o->f08);
            Mtx_TransformPoint(&o->v40, &o->v50);
        }
        break;
    case 7:
        o->h1e4 = EfxNode_GetSourceTransformId(s);
        if (o->h1e4 != 0) {
            r = EfxTransform_Find(s->f10, o->h1e4);
            o->f08 = r;
            if (r != 0) {
                Mtx_SetCurrent(r);
                Mtx_TransformPoint(&o->v40, &o->v50);
                if (((R *)s->f104)->f0c->b223 == 9) {
                    MI_CpuCopy8(o->f08, o->b130, 0x80);
                    o->f08 = o->b130;
                    o->fl1 |= 2;
                }
            }
        }
        break;
    case 9:
        o->h1e4 = o->f0c->h226;
        r = EfxTransform_Find(s->f10, o->h1e4);
        o->f08 = r;
        if (r != 0) {
            MI_CpuCopy8(r, o->b130, 0x80);
            o->f08 = o->b130;
            o->fl1 |= 2;
        }
        break;
    case 10:
        q = (S *)s->f104;
        if (q == 0) {
            o->f08 = 0;
        } else {
            Q *qq = (Q *)q;
            o->f1ec = q;
            o->f1f0 = (u8 *)qq->f04->f10;
            o->h1f4 = qq->f04->bf;
            o->h1f6 = qq->f04->be;
            o->f08 = o->b130;
            MTX_Identity44_(o->b130);
            o->v160 = qq->v50;
            MTX_Identity44_(&o->v170);
            o->v1a0 = qq->v50;
            o->fl1 |= 4;
        }
        break;
    default:
        o->f08 = 0;
        o->v50 = o->v40;
        break;
    }
    o->v60 = o->v50;
    o->f30 = func_ov000_01ffed38(a->sub, t);
    o->f34 = s->fe0;
    o->f38 = s->fe4;
    o->f3c = s->fe8;
    o->va0 = s->v8c;
    o->vb0 = s->v9c;
    o->vc0 = s->vac;
    o->vd0 = s->vbc;
    o->ve0 = s->vcc;
    if (o->f10->b49_1) o->f1d0 = s->fdc; else o->f1d0 = 0x10101010;
    if (data_0212876c.f34 != 0x10101010) {
        func_020363b0(&o->f1d0, data_021287a0, &o->f1d0, 1);
    }
    o->vf0 = o->vc0;
    o->v100 = o->ve0;
    o->f28 = 0;
    o->f20 = 0;
    o->f24 = 0;
    o->b0 = o->f10->b44;
    i = 0;
    goto cond;
body:
    o->f1b0[i] = -1;
    i++;
cond:
    if (i < 8) goto body;
    o->f2c = 0;
    o->h2 = 0;
    o->fl1 &= ~1;
    o->f120 = 0;
    o->f124 = 0x1000;
    o->f128 = 0;
    o->f1c = *data_02128b80;
    o->f1d8 = o->f34;
    o->f1e0 = o->f3c;
    o->f1dc = o->f38;
    if (o->f10->b44 == 0) EfxNode_ProcessActivationSlots(1, o);
    o->f1e8 = gEfxCurrentNode->f10;
    return 1;
}
