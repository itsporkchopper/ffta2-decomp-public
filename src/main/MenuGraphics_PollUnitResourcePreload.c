#include "types.h"
typedef struct { u8 pad[0x280]; u8 f280[0x20]; u8 f2a0[0x40]; u32 f2e0; u32 f2e4; u32 f2e8; u32 f2ec; u8 f2f0; u8 pad2[3]; } E;
typedef struct { u8 pad[0x90]; E e[0x18]; } W;
extern W *gMenuGraphicsUnitResourceState;
extern u32 gMenuGraphicsSubDisplayTransitionOffsetX[];
extern u32 gMenuGraphicsLowerSubDisplayTextObjectId[];
extern void MenuGraphics_InitializeState(void);
extern s32 UnitList_CollectUnits(u32, u32, u32 *, u32);
extern u32 MenuGraphics_BeginUnitResourceRead(u32, u32 *, u32 *, u32);
extern s32 MenuGraphics_PollUnitResourceRead(u32 *, u8 *, u32, u32);
extern u32 MenuGraphics_FindUnitTransferSlot(u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern void MenuGraphics_CopyUnitImageFromReadBuffer(E *, u32 *, u32, u32);
extern void MenuGraphics_QueueUnitResourceTransfers(u32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 MenuGraphics_PollUnitResourcePreload(void)
{
    u32 buf[6];
    s32 i;
    s32 n;
    s32 ok;
    E *e;
    ok = 1;
    if (gMenuGraphicsSubDisplayTransitionOffsetX[5] != 6) {
        return 0;
    }
    if (gMenuGraphicsLowerSubDisplayTextObjectId[0x15] != 0) {
        gMenuGraphicsLowerSubDisplayTextObjectId[0x15] = 0;
        MenuGraphics_InitializeState();
        n = UnitList_CollectUnits(8, 0, buf, 6);
        i = 0;
        goto c1;
    b1:
        e = &gMenuGraphicsUnitResourceState->e[i];
        e->f2e0 = buf[i];
        e->f2ec = MenuGraphics_BeginUnitResourceRead(e->f2e0, &e->f2e4, &e->f2e8, 0);
        i++;
    c1:
        if (i < n) goto b1;
    }
    if (gMenuGraphicsUnitResourceState != 0) {
        i = 0;
        goto c2;
    b2:
        {
            u32 t;
            e = &gMenuGraphicsUnitResourceState->e[i];
            if (e->f2e4 != 0) {
                if (MenuGraphics_PollUnitResourceRead(&e->f2e4, e->f280, 0, e->f2ec) != 0) {
                    t = MenuGraphics_FindUnitTransferSlot(e->f2e0);
                    MI_CpuCopy8(e->f280, e->f2a0, 0x20);
                    e->f2f0 = 0;
                    MenuGraphics_CopyUnitImageFromReadBuffer(e, &e->f2ec, 0, 1);
                    if (t != 0) {
                        MenuGraphics_QueueUnitResourceTransfers(t);
                    }
                } else {
                    ok = 0;
                }
            }
        }
        i++;
    c2:
        if (i < 0x18) goto b2;
    }
    if (ok != 0) {
        gMenuGraphicsLowerSubDisplayTextObjectId[0x15] = 1;
        gMenuGraphicsSubDisplayTransitionOffsetX[5] = 7;
        gMenuGraphicsSubDisplayTransitionOffsetX[7] = 1;
    }
    return ok;
}
