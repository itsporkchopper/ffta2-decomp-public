#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

typedef struct {
    u8 pad0[0x1dc];
    u16 f1dc;
    u16 f1de;
    s32 f1e0;
    u8 pad1[0x8];
    u8 f1ec_0 : 2;
    u8 flag2 : 1;
    u8 flag3 : 1;
    u8 pad2[3];
    s32 f1f0;
    s32 f1f4;
    s32 f1f8;
} G;
typedef struct { void *a[16]; s32 f40; s32 f44; } H;
extern G *gEfxCurrentInstance;
extern H *gEfxCurrentSequenceSlots;
extern struct { u32 f0; u32 f4; } *data_02128b80;
extern void EfxSequence_ReleaseCommandsExceptSerial(void *, s32);
extern void EfxSequence_ReleaseCommandBySerial(void *, s32);
extern s32 _s32_div_f(s32, s32);
extern void EfxNode_UpdateAll(s32);
extern s32 EfxSequence_Update(void *, s32);
extern void EfxSequence_ClearCommands(void *);
extern void Mem_FreeAny(void *);

#define GP (*(G **)g)
#define GG ((G *)g)

BOOL Efx_UpdateSequenceContexts(s32 dt0)
{
    void *g;
    s32 i;
    s32 dt;
    s32 r;
    dt = dt0;
    g = &gEfxCurrentInstance;
    r = 0;
    if (GP->flag2) {
        GP->f1de -= dt >> 12;
        if (GP->f1de == 0) {
            i = r;
            goto c1;
b1:
            if (gEfxCurrentSequenceSlots->a[i]) EfxSequence_ReleaseCommandsExceptSerial(gEfxCurrentSequenceSlots->a[i], (s16)GP->f1f8);
            i++;
c1:
            if (i < 16) goto b1;
            gEfxCurrentInstance->flag2 = 0;
        } else {
            GP->f1e0 = GP->f1de << 12;
            g = GP;
            GG->f1e0 = _s32_div_f(GG->f1e0, GG->f1dc);
        }
    }
    g = &gEfxCurrentInstance;
    if (GP->flag3) {
        GP->f1de -= dt >> 12;
        if (GP->f1de == 0) {
            i = 0;
            goto c2;
b2:
            if (gEfxCurrentSequenceSlots->a[i]) EfxSequence_ReleaseCommandBySerial(gEfxCurrentSequenceSlots->a[i], (s16)GP->f1f8);
            i++;
c2:
            if (i < 16) goto b2;
            gEfxCurrentInstance->flag3 = 0;
        } else {
            GP->f1e0 = GP->f1de << 12;
            g = GP;
            GG->f1e0 = _s32_div_f(GG->f1e0, GG->f1dc);
        }
    }
    EfxNode_UpdateAll(dt);
    i = 0;
    gEfxCurrentSequenceSlots->f44 = (s32)(((u32)gEfxCurrentSequenceSlots->f44 + (u32)dt) & 0x7fffffffu);
    goto c3;
b3:
    if (gEfxCurrentSequenceSlots->a[i] != 0) {
        if (EfxSequence_Update(gEfxCurrentSequenceSlots->a[i], dt) == 0) {
            EfxSequence_ClearCommands(gEfxCurrentSequenceSlots->a[i]);
            Mem_FreeAny(gEfxCurrentSequenceSlots->a[i]);
            gEfxCurrentSequenceSlots->a[i] = 0;
            r = 1;
        } else {
            r = 1;
        }
    }
    i++;
c3:
    if (i < 16) goto b3;
    gEfxCurrentSequenceSlots->f40 = gEfxCurrentSequenceSlots->f44 >> 12;
    if (data_02128b80->f4 != 0) r = 1;
    return r != 0;
}
