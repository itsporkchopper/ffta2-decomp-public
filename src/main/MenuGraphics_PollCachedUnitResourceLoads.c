#include "types.h"
typedef struct { u8 pad[0x280]; u8 f280[0x20]; u8 f2a0[0x40]; u32 f2e0; u32 h; u32 f2e8; u32 g; u8 b2f0; u8 b2f1; u8 fl : 1; u8 pad2 : 7; u8 b2f3; } A;
typedef struct { u8 pad[0x90]; A a[0x18]; } G;
extern G *gMenuGraphicsUnitResourceState;
extern s32 MenuGraphics_PollUnitResourceRead(void *, void *, s32, u32);
extern u32 MenuGraphics_FindUnitTransferSlot(u32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void MenuGraphics_CopyUnitImageFromReadBuffer(void *, void *, s32, s32);
extern void MenuGraphics_QueueUnitResourceTransfers(u32);
#pragma opt_strength_reduction off
s32 MenuGraphics_PollCachedUnitResourceLoads(void)
{
    s32 i;
    s32 res;
    A *a;
    u32 r;
    res = 0;
    if (gMenuGraphicsUnitResourceState == 0) return res;
    i = 0;
    goto cond;
body:
    a = &gMenuGraphicsUnitResourceState->a[i];
    if (a->h != 0) {
        if (MenuGraphics_PollUnitResourceRead(&a->h, a->f280, 0, a->g) != 0) {
            r = MenuGraphics_FindUnitTransferSlot(a->f2e0);
            MI_CpuCopy8(a->f280, a->f2a0, 0x20);
            a->b2f0 = 0;
            if (a->fl == 1) {
                MenuGraphics_CopyUnitImageFromReadBuffer(a, &a->g, 3, 1);
            } else {
                MenuGraphics_CopyUnitImageFromReadBuffer(a, &a->g, 0, 1);
            }
            if (r != 0) {
                MenuGraphics_QueueUnitResourceTransfers(r);
            }
        } else {
            res = 1;
        }
    }
    i++;
cond:
    if (i < 0x18) goto body;
    return res == 0;
}
