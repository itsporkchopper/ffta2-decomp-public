#include "types.h"

typedef struct S { u8 pad[0xa]; u8 idx[0x22]; u32 tab[1]; } S;
typedef struct T { u8 pad[0x60]; S *f60; } T;
typedef struct O {
    u8 pad0[0x38];
    u8 f38[8];
    T *f40;
    u8 pad1[0x1d0 - 0x44];
    u8 *owner;
    u8 pad2[0x1ed - 0x1d4];
    u8 b1ed;
    u8 pad3[2];
    u8 b1f0;
    u8 pad4[0x1f2 - 0x1f1];
    u16 h1f2;
    u8 pad5[0x21c - 0x1f4];
    u8 b21c;
    u8 b21d;
} O;
extern void *gEfxCurrentResourceGroup;
extern void *gEfxCurrentInstance;
extern void *data_02128f1c;
extern void *data_02128f34;
extern void *data_02128b64;
extern void *data_02128b84;
extern void *data_02128b74;
extern void *data_02128b60;
extern T **gEfxCurrentSequenceSlots;
extern void *data_02128b80;
extern u32 data_021289cc;
extern void Efx_CopyInstanceStateToContext(O *o);
extern void Efx_AttachSequenceResource(u32 v);
extern void Efx_SelectSequenceResource(u32 v);
extern u32 EfxSequence_StartCommand(T *t, u32 w, u32 b, u32 c, u32 d);

#pragma opt_propagation off
u32 Efx_StartInstanceSequence(O *a, u32 b)
{
    u8 *p = a->owner;
    T *t;
    u32 c;
    data_02128f1c = p + 0x10;
    data_02128f34 = p + 0x1c;
    data_02128b64 = p + 0x220;
    data_02128b84 = p + 0x224;
    data_02128b74 = p + 0x228;
    gEfxCurrentResourceGroup = p;
    data_02128b60 = (u8 *)a + 0x38;
    gEfxCurrentSequenceSlots = (T **)((u8 *)a + 0x40);
    data_02128b80 = (u8 *)a + 0x88;
    gEfxCurrentInstance = a;
    Efx_CopyInstanceStateToContext(a);
    t = a->f40;
    if (t == 0) {
        c = a->b1ed;
        if (c != 7) goto c30;
l1:
        Efx_AttachSequenceResource(a->b1f0);
        t = *gEfxCurrentSequenceSlots;
        if (t == 0) return 0;
        a->b1ed = 1;
        a->h1f2 |= 0x400;
        goto l2;
c30:
        if (c == 2) {
            if (b != 0) data_021289cc = 1;
            Efx_SelectSequenceResource(a->b1f0);
            data_021289cc = 0;
            a->b1ed = 1;
            t = a->f40;
            if (t == 0) return 0;
        } else {
            if (c == 1) goto l1;
            return 0;
        }
    }
l2:
    {
        S *s = t->f60;
        u8 *q = (u8 *)s + 10;
        u32 i = q[b];
        if (i == 0) return 0;
        return EfxSequence_StartCommand(t, s->tab[i], b & 0xff, a->b21c, a->b21d);
    }
}
