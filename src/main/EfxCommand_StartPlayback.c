#include "types.h"
typedef struct {
    u8 f0, f1, f2;
    u8 pad3;
    u8 pad4;
    u8 b0 : 1;
    u8 mode : 2;
    u8 pad5 : 5;
    u8 pad6[2];
    u32 f8, fc;
    u16 f10, f12;
    u8 b14 : 1;
} E;
typedef struct { u8 pad0; u8 f1, f2, f3; u8 d[16]; E *e[16]; } S;
typedef struct { S *s; s16 id; u16 f6; u32 f8; s8 fc; u8 fd, fe, ff; } C;
typedef struct { u8 pad[0xc]; u32 f0c; } G;
typedef struct { u8 pad[0x223]; } X;
extern C *gEfxCurrentCommandContext;
extern C **gEfxCurrentSequenceContext;
extern G *gEfxCurrentInstance;
extern X ***gEfxCurrentNodeResourceTableSlot;
extern s32 EfxTransform_Find(s32, s32);
extern void EfxTransform_Create(s32, s32, s32, s32, s32, s32);
extern void EfxCommand_ExecuteTimedEvents(E *, s32, s32, s32);
extern void EfxCommand_EnsureNodeTransformTree(C *, X *, s32);
extern void EfxNode_ActivateFromResources(s32, s32, s32, s32, s32, s32, s32);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 EfxCommand_StartPlayback(C *c, s32 idx0) {
    s32 idx;
    X *x;
    S *s;
    s32 i;
    E *e;
    s32 n;
    s32 z;
    s32 v;

    gEfxCurrentCommandContext = c;
    idx = idx0;
    i = 0;
    c->f6 = i;
    c->f8 = i;
    s = c->s;
    if (s->f1 == 1) {
        n = c->id;
        x = (X *)i;
        goto c1;
    b1:
        if (EfxTransform_Find(n, s->d[i]) == 0) {
            EfxTransform_Create(s->d[i], (s32)x, n, c->fc, c->fe, c->ff);
        }
        i++;
    c1:
        if (i < s->f2) goto b1;
    }
    n = c->s->f3;
    i = 1;
    if (n == 0) n = 0x10;
    x = (X *)&gEfxCurrentSequenceContext;
    goto c2;
b2:
    e = s->e[i];
    if (e != 0 && e->b0 && e->f1 == 2) {
        EfxCommand_ExecuteTimedEvents(e, c->id, c->f6, c->f8);
        if ((*(C ***)x)[idx] == 0) return 0;
    }
    i++;
c2:
    if (i < n) goto b2;
    z = 0;
    i = 1;
    idx = z;
    goto c3;
b3:
    e = c->s->e[i];
    if (e == 0) goto next;
    if (!e->b0) goto next;
    if (e->mode == 1) {
        if (!(gEfxCurrentInstance->f0c & (1 << c->fc))) goto next;
    }
    if (e->f1 != 1) goto next;
    if (e->f10 == 0) goto next;
    x = (*gEfxCurrentNodeResourceTableSlot)[e->f10];
    if (x == 0) goto next;
    if (s->f1 == 0 && !e->b14) EfxCommand_EnsureNodeTransformTree(c, x, 0);
    if (e->f8 != 0) goto next;
    if (!e->b14) {
        v = c->id;
    } else {
        EfxCommand_EnsureNodeTransformTree(c, x, e->f0);
        v = c->id | (e->f0 << 8);
    }
    if (e->f2 == 0) {
        EfxNode_ActivateFromResources(e->f10, e->f12, e->fc - e->f8, idx, v, e->f0, idx);
    } else {
        EfxNode_ActivateFromResources(e->f10, e->f12, z, z, v, e->f0, z);
    }
next:
    i++;
c3:
    if (i < n) goto b3;
    return 1;
}
