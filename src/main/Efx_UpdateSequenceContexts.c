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
    s32 releaseSerial;
} G;
typedef struct { void *sequences[16]; s32 f40; s32 f44; } H;
extern G *gEfxCurrentInstance;
extern H *gEfxCurrentSequenceSlots;
extern struct { u32 f0; u32 f4; } *gEfxCurrentNodeContext;
extern void EfxSequence_ReleaseCommandsExceptSerial(void *, s32);
extern void EfxSequence_ReleaseCommandBySerial(void *, s32);
extern s32 _s32_div_f(s32, s32);
extern void EfxNode_UpdateAll(s32);
extern s32 EfxSequence_Update(void *, s32);
extern void EfxSequence_ClearCommands(void *);
extern void Mem_FreeAny(void *);

#define GP (*(G **)g)
#define GG ((G *)g)

BOOL Efx_UpdateSequenceContexts(s32 deltaInput)
{
    void *g;
    s32 i;
    s32 delta;
    s32 hasWork;
    delta = deltaInput;
    g = &gEfxCurrentInstance;
    hasWork = 0;
    if (GP->flag2) {
        GP->f1de -= delta >> 12;
        if (GP->f1de == 0) {
            i = hasWork;
            goto c1;
b1:
            if (gEfxCurrentSequenceSlots->sequences[i]) EfxSequence_ReleaseCommandsExceptSerial(gEfxCurrentSequenceSlots->sequences[i], (s16)GP->releaseSerial);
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
        GP->f1de -= delta >> 12;
        if (GP->f1de == 0) {
            i = 0;
            goto c2;
b2:
            if (gEfxCurrentSequenceSlots->sequences[i]) EfxSequence_ReleaseCommandBySerial(gEfxCurrentSequenceSlots->sequences[i], (s16)GP->releaseSerial);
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
    EfxNode_UpdateAll(delta);
    i = 0;
    gEfxCurrentSequenceSlots->f44 = (s32)(((u32)gEfxCurrentSequenceSlots->f44 + (u32)delta) & 0x7fffffffu);
    goto c3;
b3:
    if (gEfxCurrentSequenceSlots->sequences[i] != 0) {
        if (EfxSequence_Update(gEfxCurrentSequenceSlots->sequences[i], delta) == 0) {
            EfxSequence_ClearCommands(gEfxCurrentSequenceSlots->sequences[i]);
            Mem_FreeAny(gEfxCurrentSequenceSlots->sequences[i]);
            gEfxCurrentSequenceSlots->sequences[i] = 0;
            hasWork = 1;
        } else {
            hasWork = 1;
        }
    }
    i++;
c3:
    if (i < 16) goto b3;
    gEfxCurrentSequenceSlots->f40 = gEfxCurrentSequenceSlots->f44 >> 12;
    if (gEfxCurrentNodeContext->f4 != 0) hasWork = 1;
    return hasWork != 0;
}
