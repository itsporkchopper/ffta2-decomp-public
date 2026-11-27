#include "types.h"
#pragma opt_loop_invariants off

typedef struct T { u8 **p; } T;
typedef struct Q {
    u8 pad0[0x228]; u16 nodeResourceIds[8]; u8 k[8]; s16 h40[8]; u8 pad1[0x266 - 0x250]; u16 elementResourceIds[8];
} Q;
typedef struct Ob4 { u8 pad[0xe]; u8 b0e; u8 pad1; s32 f10; } Ob4;
typedef struct Ob {
    u8 pad0[4]; Ob4 *f4; u8 pad1[0xc - 8]; Q *f0c; u8 pad2[0x20 - 0x10]; s32 f20; s32 f24;
    u8 pad3[0x1b0 - 0x28]; s32 g[8];
} Ob;
extern T *gEfxCurrentNodeResourceTableSlot;
extern s32 Curve_EvaluateLinearIntegerChannel(u8 *p, s32 n);
extern u32 EfxNode_ActivateFromResources(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);

void EfxNode_ProcessActivationSlots(s32 mode, Ob *o)
{
    s32 r5 = o->f20;
    u32 r6 = r5 >> 12;
    Q *nodeResource = o->f0c;
    s32 i = 0;
    goto c;
b:
    switch (nodeResource->k[i]) {
    case 0:
        goto next;
    case 1:
        if (o->g[i] != -1) goto next;
        if ((u32)nodeResource->h40[i] > r6) goto next;
        o->g[i] = r6;
        r5 = o->f20 - (o->f24 << 12);
        break;
    case 2:
        if (mode != 2) goto next;
        if (o->g[i] != -1) {
            s32 v = Curve_EvaluateLinearIntegerChannel(gEfxCurrentNodeResourceTableSlot->p[nodeResource->nodeResourceIds[i]] + 0x10, r6);
            if ((u32)((r5 >> 12) - o->g[i]) < (u32)v) goto next;
        } else {
            if ((u32)nodeResource->h40[i] > r6) goto next;
        }
        o->g[i] = r6;
        break;
    case 3:
        if (mode != 3) goto next;
        r5 = o->f20 - (o->f24 << 12);
        break;
    }
    EfxNode_ActivateFromResources(nodeResource->nodeResourceIds[i], nodeResource->elementResourceIds[i], 2, r5, o->f4->f10, o->f4->b0e, (s32)o);
next:
    i++;
c:
    if (i < 8) goto b;
}
