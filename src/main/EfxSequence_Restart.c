#include "types.h"

typedef struct {
    u8 pad0;
    u8 f1;
    u8 f2[6];
    u8 f8;
    u8 f9;
    u8 pad[0xe];
    s16 f18;
    s16 f1a[6];
    s16 pad26;
    u8 pad28[4];
    void *p[16];
} S;
typedef struct {
    void *a[0x18];
    S *f60;
    s32 f64;
    s32 f68;
    s8 b0 : 1;
    s8 b1 : 1;
    s8 b2 : 1;
    s8 pad6c : 5;
    s8 f6d;
    s8 f6e;
} O;
extern O *gEfxCurrentSequenceContext;
extern struct { u8 pad[0x1ef]; u8 f1ef; u8 pad2[0xc]; s32 f1fc; } *gEfxCurrentInstance;
extern void func_0203a24c(void *);
extern void Mem_FreeAny(void *);
extern void EfxSequence_StartUntaggedCommand(O *, void *, s32);
extern s32 Efx_GetInitialOrExternalInputValue(s32);

#pragma opt_lifetimes off
#pragma opt_propagation off
void EfxSequence_Restart(O *o)
{
    s32 i;
    s32 z;
    gEfxCurrentSequenceContext = o;
    o->f64 = 0;
    o->f68 = 0;
    o->f6d = 0;
    gEfxCurrentInstance->f1fc = 0;
    i = 0;
    z = i;
    goto c1;
b1:
    if (o->a[i] != 0) {
        func_0203a24c(o->a[i]);
        Mem_FreeAny(o->a[i]);
        o->a[i] = (void *)z;
    }
    i++;
c1:
    if (i < 0x18) goto b1;
    if (o->f60->f1 != 0 && o->f60->f18 == 0) {
        EfxSequence_StartUntaggedCommand(o, o->f60->p[o->f60->f1], -1);
    }
    i = 0;
    goto c2;
b2:
    {
        S *s = o->f60;
        u8 *q = s->f2;
        u32 k = q[i];
        if (k != 0 && s->f1a[i] == 0) {
            EfxSequence_StartUntaggedCommand(o, s->p[k], -1);
            if (i == 0) gEfxCurrentInstance->f1fc = o->f6e - 1;
        }
    }
    i++;
c2:
    if (i < 6) goto b2;
    if (o->b0 == 0) return;
    if (o->f60->pad26 != 0) return;
    if (o->f60->f9 == 0) return;
    for (;;) {
        if (Efx_GetInitialOrExternalInputValue(o->f6d) != -1) {
            S *s = o->f60;
            EfxSequence_StartUntaggedCommand(o, s->p[s->f9], o->f6d);
            o->f6d++;
            return;
        }
        o->f6d++;
        if (o->f6d == gEfxCurrentInstance->f1ef) return;
    }
}
