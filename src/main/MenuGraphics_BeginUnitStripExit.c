#pragma opt_strength_reduction off
#pragma opt_common_subs off
#include "types.h"
typedef struct { u32 f0; s16 f4; u8 p6[4]; s16 fa; s16 fc; u8 pe[0x1f]; u8 fl : 1; u8 pad[2]; } Slot;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { Slot s[9]; s32 f1b0; s32 f1b4; s32 f1b8; s32 f1bc; s32 f1c0; s32 f1c4; u8 pad[0x864 - 0x1c8]; u32 b0:1; u32 b1:1; u32 b2:1; u32 b3:1; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { u32 w; u8 pad[0x2c]; } gMenuGraphicsUnitStripSlotsAfterFirstStorage[];
extern s16 gMenuGraphicsUnitStripSlotXPositionsAfterFirst[];
extern u32 Unit_GetProperty(u32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_QueueSubBg1TilePairUpdate(void);
extern void MenuGraphics_ResetStatusTextCache(s32);
extern void MenuGraphics_BeginUnitStripMarkerDrop(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
s32 MenuGraphics_BeginUnitStripExit(void) {
    u32 i;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 != 1) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    {
        Slot *p = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i];
        if (i == 8) {
            p->f0 = 0;
        } else {
            p->f0 = gMenuGraphicsUnitStripSlotsAfterFirstStorage[i].w;
            p->fl = (Unit_GetProperty(p->f0, 8) & 1) != 0;
        }
        p->f4 = gMenuGraphicsUnitStripSlotXPositionsAfterFirst[i];
        p->fa = -0x32;
        p->fc = FX_DivS32(-0x100, 0x19);
    }
    i++;
cond:
    if (i < 9) goto body;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 = 4;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b8 = 0x1000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1bc = 0x500;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c0 = 0x2000;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c4 = 0x200;
    MenuGraphics_QueueSubBg1TilePairUpdate();
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b0 = 0;
    MenuGraphics_ResetStatusTextCache(0);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b2 = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b1 = 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b3 = 0;
    MenuGraphics_BeginUnitStripMarkerDrop();
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    return 1;
}
