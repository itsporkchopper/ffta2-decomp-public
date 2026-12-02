#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_shared_sub_resources.h"
#include "menu_graphics_sub_display_transition.h"
#include "menu_graphics_sub_display_text.h"

/* Two adjacent functions of one original translation unit share this file,
   an exception to one function per file: MenuGraphics_UpdateSubDisplayTransitionState only matches when the
   unit's own initialised variables are real definitions (addressed as section
   base + offset, with function-scope statics), and they must be defined after
   MenuGraphics_UploadSubObjPaletteWithConditionalRelease to land at the ROM's offsets. This file owns .bss
   0x02130174-0x021301bc and .data 0x0211d2ac-0x0211d2e8; other functions of
   the unit reach them through gMenuGraphicsSubDisplayTransitionOffsetX and gMenuGraphicsLowerSubDisplayTextObjectId. */
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *, s32);
extern void DC_FlushRange(u32, u32);
extern void GXS_LoadOBJPltt(u32, u32, u32);
extern void Mem_FreeThunk(void *ptr);

void MenuGraphics_UploadSubObjPaletteWithConditionalRelease(void)
{
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode == 0) {
        MenuGraphics_ReleaseSubObjPalette(&gMenuGraphicsSharedSubObjPaletteResource7, 0);
    }
    gMenuGraphicsUnitStripObjPaletteResource.paletteOffset = 0;
    DC_FlushRange((u32)gMenuGraphicsUnitStripObjPaletteResource.paletteData, gMenuGraphicsUnitStripObjPaletteResource.paletteByteCount);
    GXS_LoadOBJPltt((u32)gMenuGraphicsUnitStripObjPaletteResource.paletteData, gMenuGraphicsUnitStripObjPaletteResource.paletteOffset, gMenuGraphicsUnitStripObjPaletteResource.paletteByteCount);
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) return;
    Mem_FreeThunk((void *)gMenuGraphicsUnitStripObjPaletteResource.paletteData);
    gMenuGraphicsUnitStripObjPaletteResource.paletteData = 0;
}

/* .bss block of the TU: 0x02130174 */
MenuGraphicsSubDisplayScrollOffsets gMenuGraphicsSubDisplayTransitionOffsetX = { 0 };
static MenuGraphicsSubDisplayTransitionControl subDisplayTransitionControl = { 0 };
/* .data block of the TU: 0x0211d2ac */
// linker-alias: gMenuGraphicsUpperLabelTextObjectId gMenuGraphicsLowerSubDisplayTextObjectId 0x8 .data
// linker-alias: gMenuGraphicsMessageLineTextObjectId gMenuGraphicsLowerSubDisplayTextObjectId 0xc .data
MenuGraphicsSubDisplayTextIds gMenuGraphicsLowerSubDisplayTextObjectId = { -1, 1, -1, -1 };
s16 gMenuGraphicsUnitStripFirstSlotX = -16;    /* +0x10 */
s16 gMenuGraphicsUnitStripSlotXPositionsAfterFirst[15] = { 17, 47, 77, 128, 179, 209, 239, 269, 299, 299, 299, 299, 299, 299, 299 };
static s32 menuPreparationFadeStartPending = 1;         /* +0x30 (MenuGraphics_PrepareSubDisplayForMenu only) */
static s32 sharedResourceFadeStartPending = 1;         /* +0x34 (MenuGraphics_PollSharedResourceFadeIn only) */

extern s32 Obj_GetTileTextSubBgLayer(s32 objectId);
extern s32 Obj_GetTileTextMessageId(s32 objectId);
extern void MenuGraphics_CreateSubDisplayMessageText(s32 bgIndex, s32 messageId);
extern void MenuGraphics_DestroySubDisplayMessageTextIfValid(u32 *a);
extern void MenuGraphics_CreateUpperSubDisplayText(s32 bgIndex, s32 messageId);
extern void MenuGraphics_DestroyUpperSubDisplayTextIfValid(u32 *a);
extern void MenuGraphics_CreateLowerSubDisplayText(s32 bgIndex, s32 messageId);
extern void MenuGraphics_DestroyLowerSubDisplayTextIfValid(void *a);
extern void MenuGraphics_UploadUpperSubDisplayTextTilemap(void);
extern void MenuGraphics_UploadLowerSubDisplayTextTilemap(void);
extern void MenuGraphics_UpdateUnitStripState(void);
extern void MenuGraphics_UpdateTwoDigitTileIndices(s32 forceUpdate);
extern void MenuGraphics_RebuildUnitPropertyIconStates(s32 unit, s32 forceRebuild);
extern s32 Msg_LoadGroup(s32 heapId, s32 groupNumber, s32 fromFront);
extern s32 MsgGroup_GetLoadState(s32 groupNumber);
extern void MsgGroup_Unload(s32 groupNumber);
extern void GX_SetBankForLCDC(s32 a);
extern void GX_SetBankForSubBG(s32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuGraphics_BeginSharedSubResourceLoads(void);
extern s32 MenuGraphics_FinishAndUploadSharedResourcesThunk(void);
extern void MenuGraphics_UploadStagedSubBgTilemap(void);
extern void MenuGraphics_ReallocateAndUploadSubObjPixels(void);
extern void MenuGraphics_UploadSubObjPaletteWithConditionalRelease(void);
extern void *MenuGraphics_FindUnitTransferSlot(void *k);
extern void MenuGraphics_QueueUnitResourceTransfers(void *);
extern s32 MenuGraphics_AreUnitResourceTransfersInactive(void *);
extern void *Mem_AllocSigned(s32 heapId, s32 signedSize);
extern void MenuGraphics_ClearUnitPreviewEntries(void);
extern void Bg_SetSubScroll(s32 bgLayerIndex, s32 scrollX, s32 scrollY);
extern s32 UnitList_CollectUnits(s32 mode, s32 selectionArgument, u32 *out, s32 max);
extern void MenuGraphics_BeginUnitBg2ImageLoad(u32 unit);
extern s32 MenuGraphics_FinishMirroredUnitBg2Images(void *imageScratch, void *paletteScratch);
extern void MenuGraphics_DrawAndAdvanceSubDisplayTransitions(void);

#pragma opt_strength_reduction off
#pragma opt_propagation off
void MenuGraphics_UpdateSubDisplayTransitionState(void)
{
    u32 previewUnits[6];
    u32 previousMessageTextObjectId;
    u32 previousUpperTextObjectId;
    s32 unitIndex;
    s32 r4;
    s32 t;
    void *unitTransferSlot;
    static u32 horizontalHoldCounter = 0;     /* gMenuGraphicsSubDisplayTransitionOffsetX + 0x30..0x44: used by this function only */
    static s32 sharedResourcesUploaded = 0;
    static s32 messageGroupFourteenLoadStarted = 0;
    static s32 messageGroupFifteenLoadStarted = 0;
    static void *unitBg2ImageScratch = 0;
    static void *unitBg2PaletteScratch = 0;
    static s32 loadMessageGroupsOnEntry = 1;     /* gMenuGraphicsLowerSubDisplayTextObjectId + 0x38: used by this function only */

    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripUpdatesSuspended == 1 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.unitPreviewPresentationActive == 0 && subDisplayTransitionControl.subDisplayState != 9) return;
    if (subDisplayTransitionControl.subDisplayState == 10) return;
    switch (subDisplayTransitionControl.subDisplayState) {
    case 1:
        gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY += 2;
        if (gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY < 0) return;
        gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY = 0;
        if (Obj_GetTileTextSubBgLayer(gMenuGraphicsLowerSubDisplayTextObjectId.messageLineTextObjectId) == 1) return;
        previousMessageTextObjectId = gMenuGraphicsLowerSubDisplayTextObjectId.messageLineTextObjectId;
        MenuGraphics_CreateSubDisplayMessageText(1, 0);
        MenuGraphics_DestroySubDisplayMessageTextIfValid(&previousMessageTextObjectId);
        return;
    case 2:
        gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX -= 4;
        if (gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX > 0) return;
        gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX = 0;
        t = horizontalHoldCounter;
        horizontalHoldCounter = t + 1;
        if ((u32)t <= 0x14) return;
        horizontalHoldCounter = 0;
        gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX = 0x100;
        subDisplayTransitionControl.subDisplayState = 3;
        return;
    case 3:
        gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX -= 0xc;
        if (gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX > 0) return;
        r4 = Obj_GetTileTextMessageId(gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId);
        {
            s32 upperTextObjectId = gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId;
            gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX = 0;
            if (Obj_GetTileTextSubBgLayer(upperTextObjectId) == 1) return;
        }
        previousUpperTextObjectId = gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId;
        MenuGraphics_CreateUpperSubDisplayText(1, r4);
        MenuGraphics_DestroyUpperSubDisplayTextIfValid(&previousUpperTextObjectId);
        return;
    case 5:
        r4 = gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY;
        if (r4 != 0) {
            {
                s32 primaryScaleFx12;
                primaryScaleFx12 = 0x1000 - (s32)((u32)r4 << 6);
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = primaryScaleFx12;
                gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = -primaryScaleFx12;
            }
            gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY = r4 + 1;
            if (gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY > 0) gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY = 0;
        } else {
            t = 0x1000;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12 = t;
            gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12 = -t;
        }
        return;
    case 7:
        MenuGraphics_UpdateUnitStripState();
        MenuGraphics_UpdateTwoDigitTileIndices(0);
        MenuGraphics_RebuildUnitPropertyIconStates(gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[4].unit, 0);
        return;
    case 10:
        MenuGraphics_UpdateUnitStripState();
        return;
    case 13:
        break;
    case 9:
    case 11:
        if (loadMessageGroupsOnEntry != 0) {
            messageGroupFourteenLoadStarted = Msg_LoadGroup(5, 0xe, 1);
            messageGroupFifteenLoadStarted = Msg_LoadGroup(5, 0xf, 1);
            loadMessageGroupsOnEntry = 0;
        }
        if (messageGroupFourteenLoadStarted != 0) {
            if (MsgGroup_GetLoadState(0xe) != 2) return;
        }
        if (messageGroupFifteenLoadStarted != 0) {
            if (MsgGroup_GetLoadState(0xf) != 2) return;
        }
        t = sharedResourcesUploaded;
        if (t == 0) {
            r4 = subDisplayTransitionControl.sharedResourceReloadPollCount;
            subDisplayTransitionControl.sharedResourceReloadPollCount = r4 + 1;
            if (r4 == 1) {
                GX_SetBankForLCDC(4);
                MI_CpuFill8((void *)0x6840000, 0, 0x20000);
                GX_SetBankForSubBG(4);
                MenuGraphics_BeginSharedSubResourceLoads();
                return;
            }
        }
        if (t == 0 && subDisplayTransitionControl.sharedResourceReloadPollCount > 1) {
            if (MenuGraphics_FinishAndUploadSharedResourcesThunk() == 0) return;
            sharedResourcesUploaded = 1;
            MenuGraphics_UploadStagedSubBgTilemap();
            MenuGraphics_UploadUpperSubDisplayTextTilemap();
            MenuGraphics_UploadLowerSubDisplayTextTilemap();
            MenuGraphics_ReallocateAndUploadSubObjPixels();
            MenuGraphics_UploadSubObjPaletteWithConditionalRelease();
            unitIndex = 0;
            goto c1;
        b1:
            if ((unitTransferSlot = MenuGraphics_FindUnitTransferSlot((void *)gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[unitIndex].unit)) != 0) MenuGraphics_QueueUnitResourceTransfers(unitTransferSlot);
            unitIndex++;
        c1:
            if (unitIndex < 9) goto b1;
            if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
                r4 = Obj_GetTileTextMessageId(gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId);
                MenuGraphics_DestroyUpperSubDisplayTextIfValid((u32 *)&gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId);
                MenuGraphics_CreateUpperSubDisplayText(1, r4);
            }
            if (gMenuGraphicsLowerSubDisplayTextObjectId.messageLineTextObjectId != -1) {
                MenuGraphics_DestroySubDisplayMessageTextIfValid((u32 *)&gMenuGraphicsLowerSubDisplayTextObjectId.messageLineTextObjectId);
                MenuGraphics_CreateSubDisplayMessageText(1, 0);
            }
            if (gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId != -1) {
                r4 = Obj_GetTileTextMessageId(gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId);
                MenuGraphics_DestroyLowerSubDisplayTextIfValid(&gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId);
                MenuGraphics_CreateLowerSubDisplayText(1, r4);
            }
            if (messageGroupFourteenLoadStarted != 0) {
                MsgGroup_Unload(0xe);
                messageGroupFourteenLoadStarted = 0;
            }
            if (messageGroupFifteenLoadStarted == 0) return;
            MsgGroup_Unload(0xf);
            messageGroupFifteenLoadStarted = 0;
            return;
        }
        if (t == 0) return;
        unitIndex = 0;
        goto c2;
    b2:
        if ((unitTransferSlot = MenuGraphics_FindUnitTransferSlot((void *)gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[unitIndex].unit)) != 0) {
            if (MenuGraphics_AreUnitResourceTransfersInactive(unitTransferSlot) == 0) goto d2;
        }
        unitIndex++;
    c2:
        if (unitIndex < 9) goto b2;
    d2:
        if (unitIndex != 9) return;
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.archiveVariant == 1) {
            if (unitBg2ImageScratch == 0 && unitBg2PaletteScratch == 0) {
                unitBg2ImageScratch = Mem_AllocSigned(5, 0xf00);
                unitBg2PaletteScratch = Mem_AllocSigned(5, 0xc0);
                MenuGraphics_ClearUnitPreviewEntries();
                Bg_SetSubScroll(2, 2 - 6, 0);
                UnitList_CollectUnits(2, 0, previewUnits, 6);
                unitIndex = 0;
                goto c3;
            b3:
                if (previewUnits[unitIndex] != 0) MenuGraphics_BeginUnitBg2ImageLoad(previewUnits[unitIndex]);
                unitIndex++;
            c3:
                if (unitIndex < 6) goto b3;
            }
            if (MenuGraphics_FinishMirroredUnitBg2Images(unitBg2ImageScratch, unitBg2PaletteScratch) == 0) return;
            Mem_FreeThunk(unitBg2ImageScratch);
            unitBg2ImageScratch = 0;
            Mem_FreeThunk(unitBg2PaletteScratch);
            unitBg2PaletteScratch = 0;
        }
        subDisplayTransitionControl.subDisplayState = 7;
        MenuGraphics_UpdateTwoDigitTileIndices(1);
        MenuGraphics_DrawAndAdvanceSubDisplayTransitions();
        sharedResourcesUploaded = 0;
        loadMessageGroupsOnEntry = 1;
        return;
    }
}
