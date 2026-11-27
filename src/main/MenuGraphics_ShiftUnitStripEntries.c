#include "types.h"
typedef struct { s32 id; s16 f4; s16 f6; u16 f8; s16 fa; s16 fc; u8 pad[2]; u8 sub[0x1c]; u8 f2c; u8 b2d : 1; u8 pad3[2]; } Ent;
typedef struct { Ent e[9]; s32 f1b0; s32 f1b4; s32 f1b8; s32 f1bc; s32 f1c0; s32 f1c4; u8 pad[0x6c0 - 0x1c8]; u8 f6c0; u8 pad2[0x15]; u8 f6d6; u8 pad3[0x95]; u8 f76c; } G5;
extern struct { u8 pad[0xc]; s32 fc; u8 pad2[4]; s32 f14; } gMenuGraphicsSubDisplayTransitionOffsetX;
extern G5 gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern s16 gMenuGraphicsUnitStripFirstSlotX[];
extern void MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers(void);
extern s32 Array_ContainsPointer(s32, void *, s32);
extern void MenuGraphics_ReleaseUnitTransferSlot(s32);
extern void MenuGraphics_EnsureUnitStripTransfers(void *);
extern s32 Unit_GetProperty(s32, s32);
extern s32 FX_DivS32(s32, s32);
extern void MenuGraphics_RebuildUnitStatusIconSelection(void *, s32);
extern void MenuGraphics_ClearStatusTextObject(void);
#pragma opt_lifetimes off
s32 MenuGraphics_ShiftUnitStripEntries(s32 a, s32 *buf, s32 c) {
    u8 i;
    Ent *e;
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 0 || gMenuGraphicsSubDisplayTransitionOffsetX.f14 == 6) {
        return 0;
    }
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 != 1) {
        return 0;
    }
    gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b4 = a;
    switch (a) {
    case 6:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6d6 != 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 > gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76c) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f76c;
                return 0;
            }
        } else {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 + 1;
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 > 0x14) {
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 = 0x14;
                return 0;
            }
        }
        break;
    case 5:
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 = gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 - 1;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 == 0) {
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f6c0 = 1;
            return 0;
        }
        break;
    }
    MenuGraphics_ResetUnitAnimationAndRefreshStripTransfers();
    switch (a) {
    case 6:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[0].id, buf, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[0].id);
        }
        MenuGraphics_EnsureUnitStripTransfers(buf);
        i = 0;
        goto c6;
    b6:
        e = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[i];
        e->id = buf[i];
        e->b2d = (Unit_GetProperty(e->id, 8) & 1) != 0;
        e->f4 = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (i + 1) * 2);
        e->fa = gMenuGraphicsUnitStripFirstSlotX[i];
        e->fc = (c * FX_DivS32(e->fa - e->f4, 5)) >> 12;
        MenuGraphics_RebuildUnitStatusIconSelection(e->sub, e->id);
        i++;
    c6:
        if (i < 9) goto b6;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b8 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1bc = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c0 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c4 = 0;
        break;
    case 5:
        if (Array_ContainsPointer(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[8].id, buf, 9) == 0) {
            MenuGraphics_ReleaseUnitTransferSlot(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[8].id);
        }
        MenuGraphics_EnsureUnitStripTransfers(buf);
        i = 0;
        goto c5;
    b5:
        e = &gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.e[i];
        e->id = buf[i];
        e->b2d = (Unit_GetProperty(e->id, 8) & 1) != 0;
        if (i == 0) goto sk;
        e->f4 = *(s16 *)((u8 *)gMenuGraphicsUnitStripFirstSlotX + (i - 1) * 2);
    sk:
        e->fa = gMenuGraphicsUnitStripFirstSlotX[i];
        e->fc = (c * FX_DivS32(e->fa - e->f4, 5)) >> 12;
        MenuGraphics_RebuildUnitStatusIconSelection(e->sub, e->id);
        i++;
    c5:
        if (i < 9) goto b5;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b0 = 2;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1b8 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1bc = 0x500;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c0 = 0x1000;
        gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.f1c4 = 0;
        break;
    }
    MenuGraphics_ClearStatusTextObject();
    return 1;
}
