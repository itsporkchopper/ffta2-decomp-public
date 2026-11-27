#pragma optimization_level 3
#pragma opt_loop_invariants off
#include "types.h"

typedef struct S {
    u8 pad[0x16];
    u8 lo : 4;
    u8 hi : 4;
} S;

typedef struct T {
    u8 pad[0x10];
    u8 *w10;
    u8 pad14[8];
    u8 *w1c;
    S *s[1];
} T;

typedef struct P {
    u8 b0;
    u8 pad1[0xb];
    u32 w0c;
    u8 pad10[0x1c0];
    T *t;
    struct P *next;
    u8 pad1d8[0x10];
    u16 h1e8;
    u8 b1ea;
    u8 b1eb;
    u8 f1ec : 1;
    u8 g1ec : 7;
    u8 b1ed;
    u8 pad1ee[2];
    u8 b1f0;
    u8 b1f1;
    u16 lo1f2 : 4;
    u16 mid1f2 : 4;
    u16 hi1f2 : 8;
} P;

typedef struct {
    u8 pad[0x28];
    u16 h28;
} G;

extern G gEfxResourceGroupsByType;
extern P *gEfxInstancesByType[];
extern u8 *gEfxCurrentResourceNodeListPointerStorage;
extern u8 *gEfxCurrentResourceGroup;
extern P *gEfxCurrentInstance;
extern u8 *gEfxCurrentSequenceResourceTable;
extern u8 *gEfxCurrentTransformResourceTableSlot;
extern u8 *gEfxCurrentNodeResourceTableSlot;
extern u8 *gEfxCurrentElementResourceTableSlot;
extern u8 *gEfxCurrentTransformList;
extern u8 *gEfxCurrentSequenceSlots;
extern u8 *gEfxCurrentNodeContext;
extern void Efx_CopyInstanceStateToContext(P *);
extern void EfxTransform_UpdateAll(u32);
extern void EfxNode_UpdateFilteredTransformElementsFixedStep(void);
extern s32 Efx_UpdateSequenceContexts(u32);
extern void Efx_ClearSequencesAndRequestHandleRelease(void);
extern void Efx_SelectSequenceResource(u32);
extern void EfxCommon_UnregisterInstance(P *);
extern void Efx_ReleaseInstance(P *);
extern void EfxPool_TryReleaseInstance(P *);
extern void EfxMap_ReleaseInstance(P *);

void Efx_UpdateInstancesByType(u32 idx)
{
    P *next;
    u8 *q;
    P *p;
    u8 n;
    u32 a;
    u32 f;
    u32 b;
    u32 m;

    a = 0;
    b = a;
    if (((gEfxResourceGroupsByType.h28 >> (idx - 1)) & 1) == 0) {
        a = 1;
    }
    p = gEfxInstancesByType[idx];
    if (p == 0) {
        return;
    }
    goto cond;
body:
    f = a & 1;
    next = p->next;
    if (f != 0 && p->b1ed != 1) {
        goto skip;
    }
    q = (u8 *)p->t;
    gEfxCurrentResourceNodeListPointerStorage = q + 0x10;
    gEfxCurrentSequenceResourceTable = q + 0x1c;
    gEfxCurrentTransformResourceTableSlot = q + 0x220;
    gEfxCurrentNodeResourceTableSlot = q + 0x224;
    gEfxCurrentElementResourceTableSlot = q + 0x228;
    gEfxCurrentResourceGroup = q;
    gEfxCurrentTransformList = (u8 *)p + 0x38;
    gEfxCurrentSequenceSlots = (u8 *)p + 0x40;
    gEfxCurrentNodeContext = (u8 *)p + 0x88;
    gEfxCurrentInstance = p;
    Efx_CopyInstanceStateToContext(p);
    switch (p->b1ed) {
    case 0:
    case 7:
        break;
    case 1:
        if (f != 0) {
            EfxTransform_UpdateAll(0);
            EfxNode_UpdateFilteredTransformElementsFixedStep();
            goto skip;
        }
    top:
        if (p->h1e8 != 0) {
            if (p->h1e8 < 2) {
                p->h1e8 = 0;
            } else {
                p->h1e8 -= 2;
            }
            goto skip;
        }
        if (p->b1ea != 0) {
            p->b1eb++;
            if (p->b1eb <= p->b1ea) {
                goto skip;
            }
            p->b1eb = 0;
        }
        EfxTransform_UpdateAll(0x2000);
        if (Efx_UpdateSequenceContexts(0x2000) == 0) {
            Efx_ClearSequencesAndRequestHandleRelease();
            switch (p->f1ec) {
            case 0:
                p->b1f1 = 0;
                p->w0c = 0;
                p->b1ed = 2;
                break;
            case 1:
                if (idx == 3) {
                    n = p->t->s[p->b1f0]->hi;
                    if (n == 0) {
                        p->b1ed = 3;
                    } else if (n == p->lo1f2) {
                        p->b1ed = 3;
                    } else {
                        p->b1ed = 7;
                    }
                } else {
                    p->b1ed = 3;
                }
                break;
            }
        } else if (b != 0) {
            b = 0;
            goto top;
        }
        break;
    case 2:
        Efx_SelectSequenceResource(p->b1f0);
        p->b1ed = 1;
        break;
    case 3:
        switch (p->b0) {
        case 2:
            EfxCommon_UnregisterInstance(p);
            Efx_ReleaseInstance(p);
            break;
        case 1:
            EfxPool_TryReleaseInstance(p);
            break;
        case 3:
            EfxMap_ReleaseInstance(p);
            break;
        default:
            Efx_ReleaseInstance(p);
            break;
        }
        break;
    case 4:
        Efx_SelectSequenceResource(p->b1f0);
        p->b1ed = 5;
        break;
    case 5:
        m = p->mid1f2;
        if (m != 0) {
            p->mid1f2 = m + 0xffff;
            p->b1ed = 1;
        }
        break;
    case 6:
        EfxTransform_UpdateAll(0x2000);
        if (Efx_UpdateSequenceContexts(0x2000) == 0) {
            Efx_ClearSequencesAndRequestHandleRelease();
            p->b1ed = 4;
        }
        p->b1ed = 5;
        break;
    }
skip:
    p = next;
cond:
    if (p != 0) goto body;
}
