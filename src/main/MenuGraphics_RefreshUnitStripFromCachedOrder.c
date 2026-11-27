#include "types.h"
#pragma opt_propagation off
typedef struct { s32 id; s16 f4; s16 f6; u16 f8; s16 fa; s16 fc; u8 pad[2]; u8 sub[0x1c]; u8 f2c; u8 b2d : 1; u8 pad3[2]; } Ent;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
typedef struct { Ent e[9]; s32 f1b0; u8 pad[0x6c0 - 0x1b4]; u8 f6c0; u8 pad2[0x864 - 0x6c1]; u32 pad3 : 10; u32 b10 : 1; u32 pad4 : 21; } G5;
extern G5 gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern struct { u8 pad[0x10]; s16 f10; u8 pad2[6]; s16 f18; } gMenuGraphicsLowerSubDisplayTextObjectId;
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern s16 gMenuGraphicsUnitStripSlotXPositionsAfterFirst[];
extern s32 MenuGraphics_GetSelectedUnit(void);
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
extern void MenuGraphics_RebuildStripStatusIconSelections(void);
extern void MenuGraphics_ClearStatusTextObject(void);
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern s32 Array_ContainsPointer(s32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(s32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern s32 Unit_GetProperty(s32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, s32);
extern void MenuGraphics_BeginUnitStripRecenter(s32);
#pragma opt_strength_reduction off
s32 MenuGraphics_RefreshUnitStripFromCachedOrder(void) {
    s32 buf[9];
    s32 id;
    u32 i;
    Ent *e;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 != 1) {
        return 0;
    }
    id = MenuGraphics_GetSelectedUnit();
    Battle_CopyCachedUnitOrder(buf, -4, 9);
    buf[0] = id;
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b10 == 1) {
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b10 = 0;
        MenuGraphics_RebuildStripStatusIconSelections();
        MenuGraphics_ClearStatusTextObject();
        MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
        return 1;
    }
    i = 0;
    goto c1;
b1:
    if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[i].id, buf, 9) == 0) {
        MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[i].id);
    }
    i++;
c1:
    if (i < 9) goto b1;
    MenuGraphics_EnsureUnitStripTransfers(buf);
    i = 0;
    goto c2;
b2:
    e = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[i];
    e->id = buf[i];
    e = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[i];
    e->b2d = (Unit_GetProperty(e->id, 8) & 1) != 0;
    e->f4 = i == 0 ? gMenuGraphicsLowerSubDisplayTextObjectId.f18 : gMenuGraphicsUnitStripSlotXPositionsAfterFirst[i];
    e->fa = i == 0 ? gMenuGraphicsLowerSubDisplayTextObjectId.f10 : gMenuGraphicsUnitStripFirstSlotX[i];
    e->fc = FX_DivS32(e->fa - e->f4, 10);
    MenuGraphics_RebuildUnitStatusIconSelection(e->sub, e->id);
    i++;
c2:
    if (i < 9) goto b2;
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 = 1;
    MenuGraphics_BeginUnitStripRecenter(0);
    return 1;
}
