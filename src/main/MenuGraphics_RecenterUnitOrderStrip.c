#include "types.h"
typedef struct { u32 f0; s16 f4; u8 p6[4]; s16 fa; s16 fc; u8 pe[2]; u8 f10[0x1d]; u8 fl : 1; u8 pad[2]; } Slot;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern struct { Slot s[9]; s32 f1b0; u8 pad[0x6c0 - 0x1b4]; u8 f6c0; u8 pad2[0x15]; u8 f6d6; } gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Battle_FindCachedUnitOrderIndex(s32, s32);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern s32 Array_ContainsPointer(u32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(u32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern u32 Unit_GetProperty(u32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, u32);
extern void MenuGraphics_BeginUnitStripRecenter(s32);
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
s32 MenuGraphics_RecenterUnitOrderStrip(s32 a) {
    s32 buf[9];
    s32 n;
    s32 i;
    MI_CpuFill8(buf, 0, 0x24);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 != 1) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d6 != 0) {
        return 0;
    }
    n = 0;
    if (a != 0) {
        n = Battle_FindCachedUnitOrderIndex(a, 0);
        if (n == -1) n = 0;
    }
    Battle_CopyCachedUnitOrder(buf, n - 4, 9);
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 = n + 1;
    i = 0;
    goto c1;
b1:
    if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i].f0, buf, 9) == 0) {
        MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i].f0);
    }
    i++;
c1:
    if (i < 9) goto b1;
    MenuGraphics_EnsureUnitStripTransfers(buf);
    i = 0;
    goto c2;
b2:
    {
        Slot *p = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i];
        p->f0 = buf[i];
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i].fl = (Unit_GetProperty(buf[i], 8) & 1) != 0;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i].fa = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i].f4 = gMenuGraphicsUnitStripFirstSlotX[i];
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i].fc = FX_DivS32(gMenuGraphicsUnitStripFirstSlotX[i] - gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i].f4, 10);
    MenuGraphics_RebuildUnitStatusIconSelection(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i].f10, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.s[i].f0);
    i++;
c2:
    if (i < 9) goto b2;
    MenuGraphics_BeginUnitStripRecenter(1);
    return 1;
}
