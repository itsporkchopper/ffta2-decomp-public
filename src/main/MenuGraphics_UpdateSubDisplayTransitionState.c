#include "types.h"

typedef struct {
    struct { s32 f0; u8 pad[0x2c]; } e[9];
    s32 f1b0, f1b4, f1b8, f1bc, f1c0;
    u8 pad[0x6d6 - 0x1c4];
    u8 f6d6;
    u8 pad1[0x76d - 0x6d7];
    u8 f76d;
    u8 pad2[0x864 - 0x76e];
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1;
} T510;
extern T510 data_02130510;


/* Two adjacent functions of one original translation unit share this file,
   an exception to one function per file: MenuGraphics_UpdateSubDisplayTransitionState only matches when the
   unit's own initialised variables are real definitions (addressed as section
   base + offset, with function-scope statics), and they must be defined after
   MenuGraphics_UploadSubObjPaletteWithConditionalRelease to land at the ROM's offsets. This file owns .bss
   0x02130174-0x021301bc and .data 0x0211d2ac-0x0211d2e8; other functions of
   the unit reach them through gMenuGraphicsSubDisplayTransitionOffsetX and gMenuGraphicsLowerSubDisplayTextObjectId. */
extern void MenuGraphics_ReleaseSubObjPalette(void *, s32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJPltt(u32, u32, u32);
extern void Mem_FreeThunk(void *a);
extern struct { u32 pad[4]; u32 f10; u32 f14; u32 f18; } gMenuGraphicsUnitStripObjPaletteResource;
extern char gMenuGraphicsSharedSubObjPaletteResource7[];

void MenuGraphics_UploadSubObjPaletteWithConditionalRelease(void)
{
    if (data_02130510.f6d6 == 0) {
        MenuGraphics_ReleaseSubObjPalette(gMenuGraphicsSharedSubObjPaletteResource7, 0);
    }
    gMenuGraphicsUnitStripObjPaletteResource.f18 = 0;
    DC_FlushRange(gMenuGraphicsUnitStripObjPaletteResource.f14, gMenuGraphicsUnitStripObjPaletteResource.f10);
    GXS_LoadOBJPltt(gMenuGraphicsUnitStripObjPaletteResource.f14, gMenuGraphicsUnitStripObjPaletteResource.f18, gMenuGraphicsUnitStripObjPaletteResource.f10);
    if (data_02130510.f6d6 != 0) return;
    Mem_FreeThunk((void *)gMenuGraphicsUnitStripObjPaletteResource.f14);
    gMenuGraphicsUnitStripObjPaletteResource.f14 = 0;
}

/* .bss block of the TU: 0x02130174 */
s16 gMenuGraphicsSubDisplayTransitionOffsetX = 0;      /* +0x00 */
static s16 v2 = 0;          /* +0x02 */
static s32 b04 = 0;
static s32 b08 = 0;
static s32 b0c = 0;
static s32 b10 = 0;
static s32 state = 0;       /* +0x14 */
static s32 b18 = 0;
static s32 b1c = 0;
static s32 b20 = 0;
static s32 b24 = 0;
static s32 b28 = 0;
static u32 v2c = 0;         /* +0x2c */
/* .data block of the TU: 0x0211d2ac */
s32 gMenuGraphicsLowerSubDisplayTextObjectId = -1;     /* +0x00 */
static s32 d04 = 1;
s32 gMenuGraphicsUpperLabelTextObjectId = -1;     /* +0x08 */
s32 gMenuGraphicsMessageLineTextObjectId = -1;     /* +0x0c */
s16 gMenuGraphicsUnitStripFirstSlotX = -16;    /* +0x10 */
s16 gMenuGraphicsUnitStripSlotXPositionsAfterFirst[15] = { 17, 47, 77, 128, 179, 209, 239, 269, 299, 299, 299, 299, 299, 299, 299 };
static s32 d30 = 1;         /* +0x30 (MenuGraphics_PrepareSubDisplayForMenu only) */
static s32 d34 = 1;         /* +0x34 (MenuGraphics_PollSharedResourceFadeIn only) */

extern s32 Obj_GetTileTextSubBgLayer(s32 a);
extern s32 Obj_GetTileTextMessageId(s32 a);
extern void MenuGraphics_CreateSubDisplayMessageText(s32 a, s32 b);
extern void MenuGraphics_DestroySubDisplayMessageTextIfValid(u32 *a);
extern void MenuGraphics_CreateUpperSubDisplayText(s32 a, s32 b);
extern void MenuGraphics_DestroyUpperSubDisplayTextIfValid(u32 *a);
extern void MenuGraphics_CreateLowerSubDisplayText(s32 a, s32 b);
extern void MenuGraphics_DestroyLowerSubDisplayTextIfValid(void *a);
extern void MenuGraphics_UploadUpperSubDisplayTextTilemap(void);
extern void MenuGraphics_UploadLowerSubDisplayTextTilemap(void);
extern void MenuGraphics_UpdateUnitStripState(void);
extern void MenuGraphics_UpdateTwoDigitTileIndices(s32 a);
extern void MenuGraphics_RebuildUnitPropertyIconStates(s32 a, s32 b);
extern s32 Msg_LoadGroup(s32 a, s32 b, s32 c);
extern s32 MsgGroup_GetLoadState(s32 a);
extern void MsgGroup_Unload(s32 a);
extern void GX_SetBankForLCDC(s32 a);
extern void GX_SetBankForSubBG(s32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuGraphics_BeginSharedSubResourceLoads(void);
extern s32 MenuGraphics_FinishAndUploadSharedResourcesThunk(void);
extern void MenuGraphics_UploadStagedSubBgTilemap(void);
extern void MenuGraphics_ReallocateAndUploadSubObjPixels(void);
extern void MenuGraphics_UploadSubObjPaletteWithConditionalRelease(void);
extern void *MenuGraphics_FindUnitTransferSlot(void *a);
extern void MenuGraphics_QueueUnitResourceTransfers(void *);
extern s32 MenuGraphics_AreUnitResourceTransfersInactive(void *);
extern void *Mem_AllocSigned(s32 a, s32 b);
extern void MenuGraphics_ClearUnitPreviewEntries(void);
extern void Bg_SetSubScroll(s32 a, s32 b, s32 c);
extern s32 UnitList_CollectUnits(s32 a, s32 b, u32 *c, s32 d);
extern void MenuGraphics_BeginUnitBg2ImageLoad(u32 a);
extern s32 MenuGraphics_FinishMirroredUnitBg2Images(void *a, void *b);
extern void MenuGraphics_DrawAndAdvanceSubDisplayTransitions(void);

#pragma opt_strength_reduction off
#pragma opt_propagation off
void MenuGraphics_UpdateSubDisplayTransitionState(void)
{
    u32 arr[6];
    u32 x4;
    u32 x0;
    s32 i;
    s32 r4;
    s32 t;
    void *entry;
    static u32 v30 = 0;     /* gMenuGraphicsSubDisplayTransitionOffsetX + 0x30..0x44: used by this function only */
    static s32 v34 = 0;
    static s32 v38 = 0;
    static s32 v3c = 0;
    static void *v40 = 0;
    static void *v44 = 0;
    static s32 d38 = 1;     /* gMenuGraphicsLowerSubDisplayTextObjectId + 0x38: used by this function only */

    if (data_02130510.b6 == 1 && data_02130510.b8 == 0 && state != 9) return;
    if (state == 10) return;
    switch (state) {
    case 1:
        v2 += 2;
        if (v2 < 0) return;
        v2 = 0;
        if (Obj_GetTileTextSubBgLayer(gMenuGraphicsMessageLineTextObjectId) == 1) return;
        x4 = gMenuGraphicsMessageLineTextObjectId;
        MenuGraphics_CreateSubDisplayMessageText(1, 0);
        MenuGraphics_DestroySubDisplayMessageTextIfValid(&x4);
        return;
    case 2:
        gMenuGraphicsSubDisplayTransitionOffsetX -= 4;
        if (gMenuGraphicsSubDisplayTransitionOffsetX > 0) return;
        gMenuGraphicsSubDisplayTransitionOffsetX = 0;
        t = v30;
        v30 = t + 1;
        if ((u32)t <= 0x14) return;
        v30 = 0;
        gMenuGraphicsSubDisplayTransitionOffsetX = 0x100;
        state = 3;
        return;
    case 3:
        gMenuGraphicsSubDisplayTransitionOffsetX -= 0xc;
        if (gMenuGraphicsSubDisplayTransitionOffsetX > 0) return;
        r4 = Obj_GetTileTextMessageId(gMenuGraphicsUpperLabelTextObjectId);
        gMenuGraphicsSubDisplayTransitionOffsetX = 0;
        if (Obj_GetTileTextSubBgLayer(gMenuGraphicsUpperLabelTextObjectId) == 1) return;
        x0 = gMenuGraphicsUpperLabelTextObjectId;
        MenuGraphics_CreateUpperSubDisplayText(1, r4);
        MenuGraphics_DestroyUpperSubDisplayTextIfValid(&x0);
        return;
    case 5:
        r4 = v2;
        if (r4 != 0) {
            {
                s32 pos;
                pos = 0x1000 - (s32)((u32)r4 << 6);
                data_02130510.f1b8 = pos;
                data_02130510.f1c0 = -pos;
            }
            v2 = r4 + 1;
            if (v2 > 0) v2 = 0;
        } else {
            t = 0x1000;
            data_02130510.f1b8 = t;
            data_02130510.f1c0 = -t;
        }
        return;
    case 7:
        MenuGraphics_UpdateUnitStripState();
        MenuGraphics_UpdateTwoDigitTileIndices(0);
        MenuGraphics_RebuildUnitPropertyIconStates(data_02130510.e[4].f0, 0);
        return;
    case 10:
        MenuGraphics_UpdateUnitStripState();
        return;
    case 13:
        break;
    case 9:
    case 11:
        if (d38 != 0) {
            v38 = Msg_LoadGroup(5, 0xe, 1);
            v3c = Msg_LoadGroup(5, 0xf, 1);
            d38 = 0;
        }
        if (v38 != 0) {
            if (MsgGroup_GetLoadState(0xe) != 2) return;
        }
        if (v3c != 0) {
            if (MsgGroup_GetLoadState(0xf) != 2) return;
        }
        t = v34;
        if (t == 0) {
            r4 = v2c;
            v2c = r4 + 1;
            if (r4 == 1) {
                GX_SetBankForLCDC(4);
                MI_CpuFill8((void *)0x6840000, 0, 0x20000);
                GX_SetBankForSubBG(4);
                MenuGraphics_BeginSharedSubResourceLoads();
                return;
            }
        }
        if (t == 0 && v2c > 1) {
            if (MenuGraphics_FinishAndUploadSharedResourcesThunk() == 0) return;
            v34 = 1;
            MenuGraphics_UploadStagedSubBgTilemap();
            MenuGraphics_UploadUpperSubDisplayTextTilemap();
            MenuGraphics_UploadLowerSubDisplayTextTilemap();
            MenuGraphics_ReallocateAndUploadSubObjPixels();
            MenuGraphics_UploadSubObjPaletteWithConditionalRelease();
            i = 0;
            goto c1;
        b1:
            if ((entry = MenuGraphics_FindUnitTransferSlot((void *)data_02130510.e[i].f0)) != 0) MenuGraphics_QueueUnitResourceTransfers(entry);
            i++;
        c1:
            if (i < 9) goto b1;
            if (gMenuGraphicsUpperLabelTextObjectId != -1) {
                r4 = Obj_GetTileTextMessageId(gMenuGraphicsUpperLabelTextObjectId);
                MenuGraphics_DestroyUpperSubDisplayTextIfValid((u32 *)&gMenuGraphicsUpperLabelTextObjectId);
                MenuGraphics_CreateUpperSubDisplayText(1, r4);
            }
            if (gMenuGraphicsMessageLineTextObjectId != -1) {
                MenuGraphics_DestroySubDisplayMessageTextIfValid((u32 *)&gMenuGraphicsMessageLineTextObjectId);
                MenuGraphics_CreateSubDisplayMessageText(1, 0);
            }
            if (gMenuGraphicsLowerSubDisplayTextObjectId != -1) {
                r4 = Obj_GetTileTextMessageId(gMenuGraphicsLowerSubDisplayTextObjectId);
                MenuGraphics_DestroyLowerSubDisplayTextIfValid(&gMenuGraphicsLowerSubDisplayTextObjectId);
                MenuGraphics_CreateLowerSubDisplayText(1, r4);
            }
            if (v38 != 0) {
                MsgGroup_Unload(0xe);
                v38 = 0;
            }
            if (v3c == 0) return;
            MsgGroup_Unload(0xf);
            v3c = 0;
            return;
        }
        if (t == 0) return;
        i = 0;
        goto c2;
    b2:
        if ((entry = MenuGraphics_FindUnitTransferSlot((void *)data_02130510.e[i].f0)) != 0) {
            if (MenuGraphics_AreUnitResourceTransfersInactive(entry) == 0) goto d2;
        }
        i++;
    c2:
        if (i < 9) goto b2;
    d2:
        if (i != 9) return;
        if (data_02130510.f76d == 1) {
            if (v40 == 0 && v44 == 0) {
                v40 = Mem_AllocSigned(5, 0xf00);
                v44 = Mem_AllocSigned(5, 0xc0);
                MenuGraphics_ClearUnitPreviewEntries();
                Bg_SetSubScroll(2, 2 - 6, 0);
                UnitList_CollectUnits(2, 0, arr, 6);
                i = 0;
                goto c3;
            b3:
                if (arr[i] != 0) MenuGraphics_BeginUnitBg2ImageLoad(arr[i]);
                i++;
            c3:
                if (i < 6) goto b3;
            }
            if (MenuGraphics_FinishMirroredUnitBg2Images(v40, v44) == 0) return;
            Mem_FreeThunk(v40);
            v40 = 0;
            Mem_FreeThunk(v44);
            v44 = 0;
        }
        state = 7;
        MenuGraphics_UpdateTwoDigitTileIndices(1);
        MenuGraphics_DrawAndAdvanceSubDisplayTransitions();
        v34 = 0;
        d38 = 1;
        return;
    }
}
