#include "types.h"
typedef struct { s32 f0; s16 h4; s16 h6; u8 pad8[4]; s16 hc; u8 padE[2]; u8 f10[0x10]; s32 f20; u8 f24; u8 f25; s8 f26; u8 pad27[5]; u8 f2c; u8 f2d : 1; u8 f2d_r : 7; u8 pad2e[2]; } E30;
typedef struct { s16 h0; s16 h2; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u16 f1c; u16 pad1e; u32 f20; u32 f24; } T;
typedef struct { u32 a, b; } P8;
typedef struct { u8 b0 : 1; u8 b1 : 7; } B1;
typedef struct { u8 n; u8 pos; s8 dir; u8 target; B1 fl[1]; } SL;
typedef struct { u32 a, b; u8 *e; u32 f, g, h; } A;
typedef struct { u8 pad[0xc]; u8 *fc; } PP;
typedef struct { s32 all; u8 cnt[4]; s32 w18; A a; u8 buf34[0x40]; T b; T c; s32 arr[20]; } W;
typedef struct { u32 f0; u32 f4; u32 f8; } E12x;
typedef struct { u8 pad[0x38c]; u32 f38c; u32 f390; } Z;
typedef struct { s32 f0; s32 f4; s32 f8; u8 pad[0x10]; s32 f1c; s32 f20; u32 pad24[1]; } E28;
typedef struct {
    E30 e[9]; s32 f1b0; s32 f1b4; u32 pad1b8; u32 pad1bc; u32 pad1c0; s32 f1c4;
    u8 pad1c8[0x6c0 - 0x1c8];
    u8 f6c0; u8 pad6c1[0xb]; s32 f6cc; s32 f6d0; u8 f6d4; u8 pad6d5; u8 f6d6; u8 pad6d7[0x76e - 0x6d7]; u8 f76e; u8 pad76f[0x864 - 0x76f];
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1; u32 b9 : 1; u32 b10 : 1; u32 b11 : 1;
} D510;
extern D510 data_02130510;
extern PP data_02130da0;
extern u8 gMenuGraphicsStatusTextObjectId[];
extern SL gMenuGraphicsUnitStripMarkerState;
extern u8 data_02130bbc[];
extern s16 data_02130ef4[];
extern struct { u8 pad[0xc2]; u16 hc2; } data_02130b10;
extern u8 gMenuGraphicsUnitStripFormattedValueTextBuffer[];
extern u8 data_021306d0[];
extern E28 gMenuGraphicsFirstUnitPreviewState[];
extern P8 *MenuGraphics_FindUnitSpriteGroup(void *);
extern u32 ClanPub_HasValueInOtherEntries(u32);
extern s32 MenuGraphics_IsUnitStripEntryFlagSet(u32);
extern void MenuGraphics_DrawSubSpritesWithFixedPointYScale(void *, s32, s32, s32);
extern void MenuGraphics_DrawSubSpritesWithFloatYScale(void *, s32, s32, s32);
extern void MenuGraphics_DrawSubSpriteGroup(u8 *, s32, s32, s32, u8, s8);
extern s32 UnitActor_StepStatusIconAnimation(void *);
extern s32 UnitActor_GetStatusIconIndex(u32, u32);
extern u8 UnitActor_GetStatusIconPaletteIndex(u32);
extern u32 UnitActor_GetSelectedStatusIconOrdinal(void *);
extern void Obj_DestroyById(void *);
extern s32 FX_ModS32(s32, s32);
extern s32 FX_DivS32(s32, s32);
extern s32 Msg_GetString(u32, void *, void *);
extern s32 Msg_MeasureMaxLineWidth(u32, u32);
extern s32 Text_GetLineWidth(void *, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Obj_CreateTileText(void *);
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetBattleSlotProperty(u32, u32);
extern void Battle_CopyCachedUnitOrder(void *, u32, u32);
extern void Text_FormatEncodedValue(void *, void *);
extern void Text_Concat(void *, s32, void *);
extern void MenuGraphics_ResetStatusTextCache(u32);
extern void Math_SubtractAndClampMinimum(void *, s32, s32);
extern void MenuGraphics_StoreBufferCopyById(u32, u32, u32);
extern void *Obj_FindById(s32);
typedef struct { u16 id; u16 p; u32 sz; E12x *buf; } E12;
extern E12 *MenuGraphics_FindCachedBufferCopyById(u32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#define XP(idx) ((s16)((((idx) << 3) + 0x7c) - ((data_02130510.f6c0 - 1) << 3)))
#define FC (data_02130da0.fc)
void MenuGraphics_DrawUnitStripAndPreviews(void)
{
    D510 *unitStripState;
    P8 *unitSpriteGroup;
    s32 hasMoreMarkerEntries;
    W drawWorkspace;
    u32 r4;
    s32 i;
    u32 r6;
    u32 centerUnit;
    E30 *stripEntry;
    u32 r9;
    s32 decimalQuotient;
    s32 t;
    u8 *propertyIconGroupCounts;
    s32 *cachedUnitOrder;
    u32 wrappedMarkerIndex;
    s32 markerIndex;
    u8 *markerSpriteData;
    SL *stripMarkerState;
    u8 *indicatorSpriteGroup;
    s32 cc;
    s32 previewByteOffset;
    unitStripState = &data_02130510;
    drawWorkspace.all = 1;
    centerUnit = unitStripState->e[4].f0;
    i = 0;
    goto cond;
body:
    stripEntry = &data_02130510.e[i];
    unitSpriteGroup = MenuGraphics_FindUnitSpriteGroup(stripEntry);
    if (unitSpriteGroup == 0) goto next;
    ((volatile W *)&drawWorkspace)->all = 0;
    unitStripState = &data_02130510;
    if (((volatile D510 *)unitStripState)->f6d6 == 0) {
        if (unitStripState->f6c0 + i - 5 >= 0x14) goto after;
    }
    if (data_02130510.b1 != 0) {
        r6 = UnitActor_StepStatusIconAnimation(stripEntry->f10);
        r4 = UnitActor_GetStatusIconIndex(stripEntry->f25, stripEntry->f0);
        if (i == 4) {
            if (stripEntry->f24 == 0) {
                if (data_02130510.f6cc != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
                goto L7398;
            }
            if ((stripEntry->f24 == 1 || r6 != 0) && r4 != -1) {
                r9 = (s8)(i + 8);
                if (stripEntry->f24 == 1) r9 = -1;
                MenuGraphics_DrawSubSpriteGroup(FC + ((r4 + 0xf) << 3), 0x14, 0x68, r9, 2, UnitActor_GetStatusIconPaletteIndex(r4));
            }
            r9 = UnitActor_GetSelectedStatusIconOrdinal(stripEntry->f10);
            r4 = FX_ModS32(r9, 10);
            decimalQuotient = FX_DivS32(r9, 10);
            MenuGraphics_DrawSubSpriteGroup(FC + ((r4 + 0x3c) << 3), 0x18, 0x61, -1, 2, 3);
            r4 = decimalQuotient;
            MenuGraphics_DrawSubSpriteGroup(FC + ((r4 + 0x3c) << 3), 0x13, 0x61, -1, 2, 3);
            r9 = stripEntry->f24;
            r4 = FX_ModS32(r9, 10);
            decimalQuotient = FX_DivS32(r9, 10);
            MenuGraphics_DrawSubSpriteGroup(FC + ((r4 + 0x3c) << 3), 0x26, 0x61, -1, 2, 3);
            r4 = decimalQuotient;
            MenuGraphics_DrawSubSpriteGroup(FC + ((r4 + 0x3c) << 3), 0x21, 0x61, -1, 2, 3);
            MenuGraphics_DrawSubSpriteGroup(FC + 0x230, 0x80, 0x5f, -1, 2, -1);
            if (stripEntry->f24 == 1 || r6 != 0) {
                if (data_02130510.f6d4 == stripEntry->f25 && data_02130510.f6cc != -1) goto L7398;
                r4 = (u16)(stripEntry->f25 + 0x2ee0);
                if (data_02130510.f6cc != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
                MI_CpuFill8(&drawWorkspace.c, 0, 0x28);
                drawWorkspace.c.f18 = 1;
                drawWorkspace.c.f10 = 0;
                drawWorkspace.c.h0 = 0x28;
                drawWorkspace.c.h2 = 0x68;
                Msg_GetString(r4, &drawWorkspace.c.f8, &drawWorkspace.c.f14);
                drawWorkspace.c.f1c = r4;
                data_02130510.f6cc = Obj_CreateTileText(&drawWorkspace.c);
                data_02130510.f6d4 = stripEntry->f25;
            } else if (stripEntry->f24 != 1) {
                if (data_02130510.f6cc != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
            }
        } else {
            if (r6 != 0 && r4 != -1) {
                MenuGraphics_DrawSubSpriteGroup(FC + ((r4 + 0xf) << 3), (s16)(stripEntry->h4 - 8), (s16)(stripEntry->f26 + 0x86), (s8)(i + 8), 1, UnitActor_GetStatusIconPaletteIndex(r4));
            }
        }
    }
L7398:
    if (i == 4 && data_02130510.b2 != 0) {
        r6 = (u16)Unit_GetProperty(centerUnit, 0xc);
        r4 = 0;
        t = ((Unit_GetProperty(centerUnit, 8) & 0x20) != 0) ? 1 : r4;
        if (t != 0) {
            t = ((Unit_GetProperty(centerUnit, 8) & 0x80) != 0) ? 1 : 0;
            if (t != 0) r4 = 1;
        }
        if (r4 != 0) {
            MenuGraphics_DrawSubSpriteGroup(FC + 0x240, 0x80, 0x5f, -1, 2, -1);
        } else {
            r9 = Unit_GetProperty(centerUnit, 0xe);
            r4 = FX_ModS32(r9, 10);
            decimalQuotient = FX_DivS32(r9, 10);
            MenuGraphics_DrawSubSpriteGroup(FC + ((r4 + 0x3c) << 3), 0x9a, 0x61, -1, 2, -1);
            r4 = decimalQuotient;
            MenuGraphics_DrawSubSpriteGroup(FC + ((r4 + 0x3c) << 3), 0x95, 0x61, -1, 2, -1);
            if (data_02130510.e[4].f2d == 1) {
                MenuGraphics_DrawSubSpriteGroup(FC + 0x250, 0x80, 0x5f, -1, 2, -1);
            } else {
                MenuGraphics_DrawSubSpriteGroup(FC + 0x1d8, 0x80, 0x5f, -1, 2, -1);
            }
        }
        if (r6 == data_02130b10.hc2) {
            r4 = 0;
            t = ((Unit_GetProperty(centerUnit, 8) & 0x20) != 0) ? 1 : r4;
            if (t != 0) {
                t = ((Unit_GetProperty(centerUnit, 8) & 0x80) != 0) ? 1 : 0;
                if (t != 0) r4 = 1;
            }
            if (r4 == 0) goto L7754;
            if (data_02130510.b11 != 1) goto L7754;
        }
        MenuGraphics_ResetStatusTextCache(r6);
        MI_CpuFill8(&drawWorkspace.b, 0, 0x28);
        drawWorkspace.b.f18 = 1;
        drawWorkspace.b.h2 = 0x68;
        r4 = 0;
        drawWorkspace.b.f10 = r4;
        r4 = 0;
        t = ((Unit_GetProperty(centerUnit, 8) & 0x20) != 0) ? 1 : r4;
        if (t != 0) {
            t = ((Unit_GetProperty(centerUnit, 8) & 0x80) != 0) ? 1 : 0;
            if (t != 0) r4 = 1;
        }
        if (r4 != 0) {
            drawWorkspace.w18 = Unit_GetBattleSlotProperty(centerUnit, 0x31);
            r4 = 0;
            Battle_CopyCachedUnitOrder(drawWorkspace.arr, r4, 0x14);
            cachedUnitOrder = drawWorkspace.arr;
            r6 = r4;
            goto c7654;
        b7644:
            { s32 cachedOrderUnit = cachedUnitOrder[r6]; if (cachedOrderUnit == centerUnit) r4++; }
            r6++;
        c7654:
            unitStripState = &data_02130510;
            if ((s32)r6 < (s32)unitStripState->f6c0) goto b7644;
            drawWorkspace.w18 = drawWorkspace.w18 + r4;
            MI_CpuFill8(&drawWorkspace.a, 0, 0x18);
            drawWorkspace.a.a = 2;
            drawWorkspace.a.e = (u8 *)&drawWorkspace.w18;
            Text_FormatEncodedValue(drawWorkspace.buf34, &drawWorkspace.a);
            r9 = Msg_GetString(0x237b, 0, 0);
            Text_Concat(gMenuGraphicsUnitStripFormattedValueTextBuffer, r9, drawWorkspace.buf34);
            drawWorkspace.b.f8 = (u32)gMenuGraphicsUnitStripFormattedValueTextBuffer;
            drawWorkspace.b.h0 = 0xb8 - (Text_GetLineWidth(gMenuGraphicsUnitStripFormattedValueTextBuffer, 0) >> 1);
            data_02130510.f6d0 = Obj_CreateTileText(&drawWorkspace.b);
        } else {
            drawWorkspace.b.f1c = r6;
            Msg_GetString(r6, &drawWorkspace.b.f8, &drawWorkspace.b.f14);
            drawWorkspace.b.h0 = 0xb8 - (Msg_MeasureMaxLineWidth(r6, 0) >> 1);
            {
                E12 *cachedTextBufferEntry = MenuGraphics_FindCachedBufferCopyById(drawWorkspace.b.f1c);
                if (cachedTextBufferEntry != 0) drawWorkspace.b.f20 = (u32)cachedTextBufferEntry->buf;
                cc = Obj_CreateTileText(&drawWorkspace.b);
                data_02130510.f6d0 = cc;
                if (cachedTextBufferEntry == 0) {
                    Z *textObject = Obj_FindById(cc);
                    MenuGraphics_StoreBufferCopyById(drawWorkspace.b.f1c, textObject->f38c, textObject->f390);
                }
            }
        }
    }
L7754:
    if (i == 4 && data_02130510.b1 != 0) {
        propertyIconGroupCounts = drawWorkspace.cnt;
        propertyIconGroupCounts[0] = 0;
        propertyIconGroupCounts[1] = 0;
        propertyIconGroupCounts[2] = 0;
        propertyIconGroupCounts[3] = 0;
        r6 = 1;
        goto c78c4;
    b77a0:
        indicatorSpriteGroup = FC + ((r6 + 0x26) << 3);
        switch (data_02130bbc[r6]) {
        case 0:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(data_02130ef4[0] + data_02130ef4[8] * drawWorkspace.cnt[0]), data_02130ef4[1], -1, 2, -1);
            drawWorkspace.cnt[0]++;
            break;
        case 2:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(data_02130ef4[4] + data_02130ef4[8] * drawWorkspace.cnt[1]), data_02130ef4[5], -1, 2, -1);
            drawWorkspace.cnt[1]++;
            break;
        case 3:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(data_02130ef4[2] + data_02130ef4[8] * drawWorkspace.cnt[2]), data_02130ef4[3], -1, 2, -1);
            drawWorkspace.cnt[2]++;
            break;
        case 4:
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, (s16)(data_02130ef4[6] + data_02130ef4[8] * drawWorkspace.cnt[3]), data_02130ef4[7], -1, 2, -1);
            drawWorkspace.cnt[3]++;
            break;
        default:
            break;
        }
        r6++;
    c78c4:
        if ((s32)r6 < 9) goto b77a0;
        if (drawWorkspace.cnt[0] != 0 || drawWorkspace.cnt[1] != 0 || drawWorkspace.cnt[2] != 0 || drawWorkspace.cnt[3] != 0) {
            MenuGraphics_DrawSubSpriteGroup(FC + 0x1d0, 0x80, 0x60, -1, 2, -1);
        }
    }
    if (stripEntry->h6 >= 0xe6) goto next;
    if (i == 4 && stripEntry->hc == 0) {
        if (stripEntry->f2d == 1) stripEntry->f2c = 5; else stripEntry->f2c = 1;
        if (data_02130510.f6d6 == 2) {
            if (ClanPub_HasValueInOtherEntries(stripEntry->f0) != 0) MenuGraphics_DrawSubSpritesWithFixedPointYScale(FC + 0x258, stripEntry->h4, stripEntry->h6, 5);
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->f0) != 0) MenuGraphics_DrawSubSpritesWithFixedPointYScale(FC + 0x260, stripEntry->h4, stripEntry->h6, 5);
        } else if (data_02130510.f6d6 == 1) {
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->f0) != 0) MenuGraphics_DrawSubSpritesWithFixedPointYScale(FC + 0x260, stripEntry->h4, stripEntry->h6, 5);
        }
        MenuGraphics_DrawSubSpritesWithFixedPointYScale(unitSpriteGroup, stripEntry->h4, stripEntry->h6, stripEntry->f2c);
        goto next;
    }
    if ((i == 3 && stripEntry->hc < 0) || (data_02130510.f1b0 == 2 && data_02130510.f1b4 == 0 && i == 0)) {
        if (stripEntry->f2d == 1) stripEntry->f2c = 6; else stripEntry->f2c = 2;
        Math_SubtractAndClampMinimum(data_021306d0, data_02130510.f1c4, 0x1000);
        if (data_02130510.f6d6 == 2) {
            if (ClanPub_HasValueInOtherEntries(stripEntry->f0) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(FC + 0x258, stripEntry->h4, stripEntry->h6, 6);
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->f0) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(FC + 0x260, stripEntry->h4, stripEntry->h6, 6);
        } else if (data_02130510.f6d6 == 1) {
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->f0) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(FC + 0x260, stripEntry->h4, stripEntry->h6, 6);
        }
        MenuGraphics_DrawSubSpritesWithFloatYScale(unitSpriteGroup, stripEntry->h4, stripEntry->h6, stripEntry->f2c);
        goto next;
    }
    if (i == 5 && stripEntry->hc > 0) {
        if (stripEntry->f2d == 1) stripEntry->f2c = 6; else stripEntry->f2c = 2;
        Math_SubtractAndClampMinimum(data_021306d0, data_02130510.f1c4, 0x1000);
        if (data_02130510.f6d6 == 2) {
            if (ClanPub_HasValueInOtherEntries(stripEntry->f0) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(FC + 0x258, stripEntry->h4, stripEntry->h6, 6);
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->f0) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(FC + 0x260, stripEntry->h4, stripEntry->h6, 6);
        } else if (data_02130510.f6d6 == 1) {
            if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->f0) != 0) MenuGraphics_DrawSubSpritesWithFloatYScale(FC + 0x260, stripEntry->h4, stripEntry->h6, 6);
        }
        MenuGraphics_DrawSubSpritesWithFloatYScale(unitSpriteGroup, stripEntry->h4, stripEntry->h6, stripEntry->f2c);
        goto next;
    }
    if (stripEntry->f2c != 3 && stripEntry->f2c != 7) {
        if (stripEntry->f2d == 1) stripEntry->f2c = 4; else stripEntry->f2c = 0;
    }
    if (data_02130510.f6d6 == 2) {
        if (ClanPub_HasValueInOtherEntries(stripEntry->f0) != 0) MenuGraphics_DrawSubSpriteGroup(FC + 0x258, stripEntry->h4, stripEntry->h6, 4, 1, -1);
        if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->f0) != 0) MenuGraphics_DrawSubSpriteGroup(FC + 0x260, stripEntry->h4, stripEntry->h6, 4, 1, -1);
    } else if (data_02130510.f6d6 == 1) {
        if (MenuGraphics_IsUnitStripEntryFlagSet(stripEntry->f0) != 0) MenuGraphics_DrawSubSpriteGroup(FC + 0x260, stripEntry->h4, stripEntry->h6, 4, 1, -1);
    }
    MenuGraphics_DrawSubSpriteGroup((u8 *)unitSpriteGroup, stripEntry->h4, stripEntry->h6, (s8)stripEntry->f2c, 1, -1);
next:
    i++;
cond:
    if (i < 9) goto body;
after:
    if (drawWorkspace.all != 0) {
        data_02130510.b9 = 1;
        if (data_02130510.f6cc != -1) Obj_DestroyById(gMenuGraphicsStatusTextObjectId);
        MenuGraphics_ResetStatusTextCache(0);
    } else {
        data_02130510.b9 = 0;
    }
    if (data_02130510.b9 == 0) {
        stripMarkerState = &gMenuGraphicsUnitStripMarkerState;
        stripMarkerState->pos += stripMarkerState->dir;
        if (stripMarkerState->pos == stripMarkerState->target) stripMarkerState->dir = 0;
        if (data_02130510.f6d6 != 0) {
            markerSpriteData = FC;
            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x188, XP((s16)(data_02130510.f6c0 - 1)), stripMarkerState->pos, -1, 3, -1);
            if (stripMarkerState->n > 1) {
                hasMoreMarkerEntries = 1;
                i = 0;
                goto c7f34;
            b7e5c:
                if (stripMarkerState->n - 1 <= i) {
                    hasMoreMarkerEntries = 0;
                    goto L7f3c;
                }
                markerIndex = (s16)(data_02130510.f6c0 - 2 - i);
                if (markerIndex < 0) {
                    markerIndex = (s16)(markerIndex + stripMarkerState->n);
                    if (stripMarkerState->n <= 8) {
                        MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                    } else {
                        MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                    }
                } else {
                    MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                }
                i++;
            c7f34:
                if (i < 3) goto b7e5c;
            L7f3c:
                if (hasMoreMarkerEntries != 0) {
                    i = 0;
                    goto c8068;
                b7f8c:
                    if (stripMarkerState->n - 1 <= i + 3) {
                        hasMoreMarkerEntries = 0;
                        goto L8070;
                    }
                    markerIndex = (s16)(data_02130510.f6c0 + i);
                    if (stripMarkerState->n <= markerIndex) {
                        markerIndex = (s16)(markerIndex - stripMarkerState->n);
                        if (stripMarkerState->n <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                        }
                    } else {
                        MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                    }
                    i++;
                c8068:
                    if (i < 3) goto b7f8c;
                }
            L8070:
                if (hasMoreMarkerEntries != 0) {
                    u8 *edgeMarkerSpriteData;
                    edgeMarkerSpriteData = FC;
                    markerIndex = (s16)(data_02130510.f6c0 - 5);
                    if (markerIndex < 0) {
                        wrappedMarkerIndex = (s16)(markerIndex + stripMarkerState->n);
                        if (stripMarkerState->n <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, XP(wrappedMarkerIndex), stripMarkerState->pos, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, XP(wrappedMarkerIndex), stripMarkerState->pos, -1, 3, -1);
                        }
                    } else {
                        if (stripMarkerState->n <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(edgeMarkerSpriteData + 0x1a8, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                        }
                    }
                    edgeMarkerSpriteData = FC;
                    markerIndex = (s16)(data_02130510.f6c0 + 3);
                    if (stripMarkerState->n <= markerIndex) {
                        wrappedMarkerIndex = (s16)(markerIndex - stripMarkerState->n);
                        if (stripMarkerState->n <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, XP(wrappedMarkerIndex), stripMarkerState->pos, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, XP(wrappedMarkerIndex), stripMarkerState->pos, -1, 3, -1);
                        }
                    } else {
                        if (stripMarkerState->n <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(edgeMarkerSpriteData + 0x198, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                        }
                    }
                    if (stripMarkerState->n > 8) {
                        i = 0;
                        goto c835c;
                    b82cc:
                        markerIndex = (s16)(data_02130510.f6c0 + 4 + i);
                        if (stripMarkerState->n <= markerIndex) markerIndex = (s16)(markerIndex - stripMarkerState->n);
                        if (stripMarkerState->n <= 8) {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x190, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                        } else {
                            MenuGraphics_DrawSubSpriteGroup(markerSpriteData + 0x1a0, XP(markerIndex), stripMarkerState->pos, -1, 3, -1);
                        }
                        i++;
                    c835c:
                        if (i < stripMarkerState->n - 9) goto b82cc;
                    }
                }
            }
        } else {
            i = 0;
            goto c845c;
        b838c:
            {
                u32 markerVariantOffset = 0;
                if (stripMarkerState->fl[i].b0 == 1) markerVariantOffset = 4;
                cc = data_02130510.f6c0;
                if (i == cc - 5) {
                    indicatorSpriteGroup = FC + ((markerVariantOffset + 0x35) << 3);
                } else if (i == cc - 1) {
                    if (markerVariantOffset == 0) indicatorSpriteGroup = FC + 0x188; else indicatorSpriteGroup = FC + 0x248;
                } else if (i >= cc - 4 && i <= cc + 2) {
                    indicatorSpriteGroup = FC + ((markerVariantOffset + 0x32) << 3);
                } else if (i == cc + 3) {
                    indicatorSpriteGroup = FC + ((markerVariantOffset + 0x33) << 3);
                } else {
                    indicatorSpriteGroup = FC + ((markerVariantOffset + 0x34) << 3);
                }
            }
            MenuGraphics_DrawSubSpriteGroup(indicatorSpriteGroup, XP(i), stripMarkerState->pos, -1, 3, -1);
            i++;
        c845c:
            if (i < stripMarkerState->n) goto b838c;
        }
    }
    i = 0;
    cc = data_02130510.f76e;
    goto c84dc;
b8480:
    previewByteOffset = i * 0x28;
    if (*(s32 *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset) >= 2 && *(s32 *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset) <= 4) {
        MenuGraphics_DrawSubSpriteGroup(FC + 0x68, (s16)(previewByteOffset + 0x1c), (((E28 *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset))->f8 << 4) >> 16, 0, 0, -1);
        goto L84e4;
    }
    i++;
c84dc:
    if (i < cc) goto b8480;
L84e4:
    i = 0;
    goto c854c;
b8504:
    previewByteOffset = i * 0x28;
    if (*(s32 *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset) == 6) {
        MenuGraphics_DrawSubSpriteGroup(FC + 0x238, (s16)(previewByteOffset + 0x1c), (((E28 *)((u8 *)gMenuGraphicsFirstUnitPreviewState + previewByteOffset))->f20 << 4) >> 16, -1, 2, -1);
    }
    i++;
c854c:
    if (i < data_02130510.f76e) goto b8504;
}
