#include "menu_graphics_unit_strip_storage.h"
#include "menu_graphics_shared_sub_resources.h"
#include "sub_oam.h"

typedef struct { s16 transitionOffsetX; s16 transitionOffsetY; u32 bg1TilePairSourceAddress; u32 unitArchiveIndexBufferAddress; u8 *sharedSubResourcesEnabled; u32 unitPreviewSequenceComplete; u32 subDisplayState; u32 pad18; u32 unitResourcePreloadComplete; u8 pad20[0x28]; u32 lowerTextWaitCount; s32 cornerBlendDelayCount; } MenuGraphicsSubDisplayTransitionStateView;
typedef struct { s32 lowerTextObjectId; s32 lowerTextTransitionUsesResourceReset; s32 upperLabelTextObjectId; u8 pad[0x30]; s32 drawPreSwapSpriteGroups; s32 cornerBlendAlphaFx12; s32 cornerBlendAlphaStepFx12; } MenuGraphicsSubDisplayTextTransitionView;
typedef struct { s32 componentsFx12[4]; } MenuGraphicsAffineMatrix22Fx12;
extern MenuGraphicsSubDisplayTransitionStateView gMenuGraphicsSubDisplayTransitionOffsetX;
extern SubOamEntry gMenuGraphicsSubOamAffineParameterBase[];
extern MenuGraphicsSubDisplayTextTransitionView gMenuGraphicsLowerSubDisplayTextObjectId;
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void MTX_Scale22_(s32 *, u32, u32);
extern void MenuGraphics_DrawSubSpriteGroup(MenuGraphicsSpriteList *, u32, u32, s32, u32, s32);
extern void MenuGraphics_DrawFourCornerSprites(MenuGraphicsSpriteList *, u32, u32, s32, u32);
extern void Bg_SetSubScroll(s32, s32, s32);
extern s32 Obj_GetTileTextMessageId(s32);
extern s32 Obj_GetTileTextSubBgLayer(s32);
extern void MenuGraphics_CreateLowerSubDisplayText(s32, s32);
extern void MenuGraphics_DestroyLowerSubDisplayTextIfValid(s32 *);
extern void MenuGraphics_UploadLowerSubDisplayTextTilemap(void);
extern void MenuGraphics_UploadSubObjPaletteWithConditionalRelease(void);
extern void DC_FlushRange(void *, u32);
extern void GXS_LoadOAM(void *, u32, u32);
extern void MenuGraphics_ReallocateAndUploadSubObjPixels(void);
extern void MenuGraphics_ReleaseStateWhenReadsComplete(void);
extern void MenuGraphics_InitializeState(void);
extern void MenuGraphics_UploadStagedSubBgTilemap(void);
extern void MenuGraphics_UploadUpperSubDisplayTextTilemap(void);
extern void MenuGraphics_UploadRetainedSubObjPixels(void);
extern void MenuGraphics_UploadRetainedSubObjPalette(void);
extern void MenuGraphics_DrawUnitStripAndPreviews(void);
extern void MenuGraphics_QueueSubBg1TilePairUpdateFromBuffers(void);
extern void MenuGraphics_QueueSubBg1TilePairUpdate(void);
extern s32 FX_Div(s32, s32);
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
void MenuGraphics_DrawAndAdvanceSubDisplayTransitions(void)
{
    struct { u32 previousLowerTextObjectId; MenuGraphicsAffineMatrix22Fx12 reciprocalScaleMatrix; MenuGraphicsAffineMatrix22Fx12 restoredIdentityMatrix; MenuGraphicsAffineMatrix22Fx12 replacementIdentityMatrix; MenuGraphicsAffineMatrix22Fx12 defaultIdentityMatrix; } drawWorkspace;
    s32 inverseScaleFx12;
    s32 entryIndex;
    SubOamEntry *subOamBuffer;
    s16 affinePa, affinePd, affinePc, affinePb;
    s32 slotAffineBaseEntryIndex, affineComponentEntryIndex, affinePcEntryIndex, k3;
    s32 lowerTextMessageId;
    s32 matrixPdValue, matrixPcValue, matrixPbValue, matrixPaValue;
    s32 blendAlphaStepFx12, currentBlendAlphaFx12, nextBlendAlphaFx12, previewSpriteX;
    s32 matrixComponentFx12;
    s32 restoreAffinePd, restoreAffinePc, restoreAffinePb, restoreAffinePa;
    vu16 *vcountRegister;
    MenuGraphicsUnitPreviewState *previewState;
    SubOam_ClearRange(0, -1);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.sharedSubResourcesEnabled == 0) {
        MenuGraphics_QueueSubOam();
        return;
    }
    switch (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState) {
    case 0:
    case 12:
    case 13:
        MTX_Scale22_(drawWorkspace.defaultIdentityMatrix.componentsFx12, 0x1000, 0x1000);
        ((volatile SubOamEntry *)gMenuGraphicsSubOamAffineParameterBase)[0].affineParameter = drawWorkspace.defaultIdentityMatrix.componentsFx12[0] >> 4;
        ((volatile SubOamEntry *)gMenuGraphicsSubOamAffineParameterBase)[1].affineParameter = drawWorkspace.defaultIdentityMatrix.componentsFx12[1] >> 4;
        ((volatile SubOamEntry *)gMenuGraphicsSubOamAffineParameterBase)[2].affineParameter = drawWorkspace.defaultIdentityMatrix.componentsFx12[2] >> 4;
        ((volatile SubOamEntry *)gMenuGraphicsSubOamAffineParameterBase)[3].affineParameter = *(volatile s32 *)&drawWorkspace.defaultIdentityMatrix.componentsFx12[3] >> 4;
        break;
    case 1:
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x3, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x60), -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY);
        break;
    case 2:
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x3, 0x80, 0x60, -1, 3, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x5, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0xec), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x40), -1, 2, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x60), -1, 2, -1);
        break;
    case 3:
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x3, 0x80, 0x60, -1, 3, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x5, 0xec, 0x40, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists, 0x80, 0x60, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 1, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x60), -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY);
        break;
    case 4:
        gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX -= 0xc;
        if (gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX <= 0) {
            lowerTextMessageId = Obj_GetTileTextMessageId(gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId);
            gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX = 0;
            gMenuGraphicsSubDisplayTransitionOffsetX.lowerTextWaitCount = gMenuGraphicsSubDisplayTransitionOffsetX.lowerTextWaitCount + 1;
            if (gMenuGraphicsSubDisplayTransitionOffsetX.lowerTextWaitCount > 0x1e) {
                if (Obj_GetTileTextSubBgLayer(gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId) != 1) {
                    drawWorkspace.previousLowerTextObjectId = gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId;
                    MenuGraphics_CreateLowerSubDisplayText(1, lowerTextMessageId);
                    MenuGraphics_DestroyLowerSubDisplayTextIfValid((s32 *)&drawWorkspace.previousLowerTextObjectId);
                    if (gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextTransitionUsesResourceReset == 0) {
                        gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 5;
                        gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY = -0x1e;
                        gMenuGraphicsSubDisplayTransitionOffsetX.lowerTextWaitCount = 0;
                    } else {
                        vcountRegister = (vu16 *)0x4000006;
                    wl:
                        if ((s32)*vcountRegister < 0x60) goto wl;
                        if ((s32)*vcountRegister > 0x96) goto wl;
                        MenuGraphics_UploadLowerSubDisplayTextTilemap();
                        MenuGraphics_UploadSubObjPaletteWithConditionalRelease();
                        MTX_Scale22_(drawWorkspace.replacementIdentityMatrix.componentsFx12, 0x1000, 0x1000);
                        matrixPaValue = drawWorkspace.replacementIdentityMatrix.componentsFx12[0] >> 4;
                        matrixPbValue = drawWorkspace.replacementIdentityMatrix.componentsFx12[1] >> 4;
                        matrixPcValue = drawWorkspace.replacementIdentityMatrix.componentsFx12[2] >> 4;
                        matrixPdValue = drawWorkspace.replacementIdentityMatrix.componentsFx12[3] >> 4;
                        SubOam_GetBuffer()[16].affineParameter = matrixPaValue;
                        SubOam_GetBuffer()[17].affineParameter = matrixPbValue;
                        SubOam_GetBuffer()[18].affineParameter = matrixPcValue;
                        SubOam_GetBuffer()[19].affineParameter = matrixPdValue;
                        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.lists + 0xd, 0xec, 0x40, -1, 1, -1);
                        DC_FlushRange(SubOam_GetBuffer(), 0x400);
                        GXS_LoadOAM(SubOam_GetBuffer(), 0, 0x400);
                        MenuGraphics_ReallocateAndUploadSubObjPixels();
                        MenuGraphics_ReleaseStateWhenReadsComplete();
                        MenuGraphics_InitializeState();
                        gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 6;
                        gMenuGraphicsSubDisplayTransitionOffsetX.lowerTextWaitCount = 0;
                        break;
                    }
                }
            }
        }
        if (gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextTransitionUsesResourceReset == 0) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x3, 0x80, 0x60, -1, 3, -1);
        }
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x5, 0xec, 0x40, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists, 0x80, 0x60, -1, 1, -1);
        if (gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextTransitionUsesResourceReset == 0) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 1, 0x80, 0x60, -1, 3, -1);
        }
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x2, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), 0x60, -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX, 0);
        break;
    case 5:
        if (gMenuGraphicsLowerSubDisplayTextObjectId.drawPreSwapSpriteGroups != 0) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x3, 0x80, 0x60, -1, 3, -1);
            if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x5, 0xec, 0x40, -1, 1, -1);
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists, 0x80, 0x60, -1, 1, -1);
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 1, 0x80, 0x60, -1, 3, -1);
            }
            if (gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId != -1) {
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x2, 0x80, 0x60, -1, 3, -1);
            }
        }
        if (gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY != 0) {
            gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 = (s32)((u32)gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 + (u32)(gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaStepFx12 / 10));
        } else {
            gMenuGraphicsSubDisplayTransitionOffsetX.cornerBlendDelayCount = (s32)((u32)gMenuGraphicsSubDisplayTransitionOffsetX.cornerBlendDelayCount + 1u);
            if (gMenuGraphicsSubDisplayTransitionOffsetX.cornerBlendDelayCount > 5) {
                blendAlphaStepFx12 = gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaStepFx12;
                currentBlendAlphaFx12 = gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12;
                nextBlendAlphaFx12 = (s32)((u32)currentBlendAlphaFx12 + (u32)blendAlphaStepFx12);
                gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 = nextBlendAlphaFx12;
                if (nextBlendAlphaFx12 > 0x10000 && blendAlphaStepFx12 >= 0) {
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaStepFx12 = -0x888;
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 = nextBlendAlphaFx12 + -0x888;
                    MenuGraphics_UploadStagedSubBgTilemap();
                    MenuGraphics_UploadUpperSubDisplayTextTilemap();
                    MenuGraphics_UploadLowerSubDisplayTextTilemap();
                    gMenuGraphicsLowerSubDisplayTextObjectId.drawPreSwapSpriteGroups = 0;
                } else if (nextBlendAlphaFx12 < 0) {
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 = 0;
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaStepFx12 = 0;
                w2:
                    if ((s32)*(vu16 *)0x4000006 < 0x60) goto w2;
                    if ((s32)*(vu16 *)0x4000006 > 0x96) goto w2;
                    MenuGraphics_UploadRetainedSubObjPixels();
                    if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
                        MTX_Scale22_(drawWorkspace.restoredIdentityMatrix.componentsFx12, 0x1000, 0x1000);
                        restoreAffinePa = drawWorkspace.restoredIdentityMatrix.componentsFx12[0] >> 4;
                        restoreAffinePb = drawWorkspace.restoredIdentityMatrix.componentsFx12[1] >> 4;
                        restoreAffinePc = drawWorkspace.restoredIdentityMatrix.componentsFx12[2] >> 4;
                        restoreAffinePd = drawWorkspace.restoredIdentityMatrix.componentsFx12[3] >> 4;
                        SubOam_GetBuffer()[16].affineParameter = restoreAffinePa;
                        SubOam_GetBuffer()[17].affineParameter = restoreAffinePb;
                        SubOam_GetBuffer()[18].affineParameter = restoreAffinePc;
                        SubOam_GetBuffer()[19].affineParameter = restoreAffinePd;
                        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.lists + 0xd, 0xec, 0x40, -1, 1, -1);
                        DC_FlushRange(SubOam_GetBuffer(), 0x400);
                        GXS_LoadOAM(SubOam_GetBuffer(), 0, 0x400);
                    }
                    MenuGraphics_UploadRetainedSubObjPalette();
                    MenuGraphics_InitializeState();
                    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 6;
                    gMenuGraphicsSubDisplayTransitionOffsetX.cornerBlendDelayCount = 0;
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 = 0x1000;
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaStepFx12 = 0x1999;
                    gMenuGraphicsLowerSubDisplayTextObjectId.drawPreSwapSpriteGroups = 1;
                    break;
                }
            }
        }
        MenuGraphics_DrawFourCornerSprites(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x4, 0x60, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x7c), 3, (gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 >> 12) & 0xff);
        if (gMenuGraphicsLowerSubDisplayTextObjectId.drawPreSwapSpriteGroups == 0 && gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.subObjResource8Load.lists + 0x5, 0xec, 0x40, -1, 1, -1);
        }
        break;
    case 6:
        if (gMenuGraphicsSubDisplayTransitionOffsetX.unitResourcePreloadComplete != 0) {
            entryIndex = 0;
            goto c6;
        b6:
            previewState = &gMenuGraphicsFirstUnitPreviewState[entryIndex];
            previewSpriteX = entryIndex * 0x28;
            if (previewState->state == 6) {
                previewSpriteX += 0x1c;
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.lists + 0x47, (s16)previewSpriteX, ((s32)((u32)previewState->overlayYFx12 << 4)) >> 16, -1, 2, -1);
            }
            entryIndex++;
        c6:
            if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.collected.counts.previewCount) goto b6;
        } else if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.lists + 0xd, 0xec, 0x40, -1, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.bit7 == 0 ? 1 : 3, -1);
        }
        break;
    case 7:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.scrollIndicatorsEnabled * gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripScrollingEnabled != 0) {
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentationBytes.stripDisplayMode != 0) {
                { MenuGraphicsSpriteList *leftNavigationSpriteGroup = gMenuGraphicsSharedSubObjResource5LoadPrefix.lists + 0x2f; MenuGraphics_DrawSubSpriteGroup(leftNavigationSpriteGroup, 0x60, 0xa9, -1, 1, -1); }
                { MenuGraphicsSpriteList *rightNavigationSpriteGroup = gMenuGraphicsSharedSubObjResource5LoadPrefix.lists + 0x30; MenuGraphics_DrawSubSpriteGroup(rightNavigationSpriteGroup, 0x90, 0xa9, -1, 1, -1); }
            } else {
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition != 1) {
                    { MenuGraphicsSpriteList *leftNavigationSpriteGroup = gMenuGraphicsSharedSubObjResource5LoadPrefix.lists + 0x2f; MenuGraphics_DrawSubSpriteGroup(leftNavigationSpriteGroup, 0x60, 0xa9, -1, 1, -1); }
                }
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.presentation.selectedOrderPosition != 0x14) {
                    { MenuGraphicsSpriteList *rightNavigationSpriteGroup = gMenuGraphicsSharedSubObjResource5LoadPrefix.lists + 0x30; MenuGraphics_DrawSubSpriteGroup(rightNavigationSpriteGroup, 0x90, 0xa9, -1, 1, -1); }
                }
            }
        }
        if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.lists + 0xd, 0xec, 0x40, -1, 3, -1);
        }
        MenuGraphics_DrawUnitStripAndPreviews();
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.orderDigitsEnabled == 1 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.control.flags.bits.stripSpriteGroupsAbsent == 0) {
            MenuGraphics_QueueSubBg1TilePairUpdateFromBuffers();
        } else {
            MenuGraphics_QueueSubBg1TilePairUpdate();
        }
        break;
    case 9:
        return;
    default:
        break;
    }
    subOamBuffer = SubOam_GetBuffer();
    subOamBuffer[0].affineParameter = -gMenuGraphicsSubOamAffineParameterBase[0].affineParameter;
    subOamBuffer[1].affineParameter = gMenuGraphicsSubOamAffineParameterBase[1].affineParameter;
    subOamBuffer[2].affineParameter = gMenuGraphicsSubOamAffineParameterBase[2].affineParameter;
    subOamBuffer[3].affineParameter = gMenuGraphicsSubOamAffineParameterBase[3].affineParameter;
    subOamBuffer[16].affineParameter = gMenuGraphicsSubOamAffineParameterBase[0].affineParameter;
    subOamBuffer[17].affineParameter = gMenuGraphicsSubOamAffineParameterBase[1].affineParameter;
    subOamBuffer[18].affineParameter = gMenuGraphicsSubOamAffineParameterBase[2].affineParameter;
    subOamBuffer[19].affineParameter = gMenuGraphicsSubOamAffineParameterBase[3].affineParameter;
    inverseScaleFx12 = FX_Div(0x1000, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.primaryScaleFx12);
    MTX_Scale22_(drawWorkspace.reciprocalScaleMatrix.componentsFx12, inverseScaleFx12, inverseScaleFx12);
    matrixComponentFx12 = drawWorkspace.reciprocalScaleMatrix.componentsFx12[0]; affinePa = matrixComponentFx12 >> 4;
    matrixComponentFx12 = drawWorkspace.reciprocalScaleMatrix.componentsFx12[1]; affinePb = matrixComponentFx12 >> 4;
    matrixComponentFx12 = drawWorkspace.reciprocalScaleMatrix.componentsFx12[2]; affinePc = matrixComponentFx12 >> 4;
    matrixComponentFx12 = drawWorkspace.reciprocalScaleMatrix.componentsFx12[3]; affinePd = matrixComponentFx12 >> 4;
    /* Use unsigned halfword stores where the ROM zero-extends the coefficients. */
    subOamBuffer[4].affineParameter = -affinePa;
    *(u16 *)&subOamBuffer[5].affineParameter = (u16)affinePb;
    *(u16 *)&subOamBuffer[6].affineParameter = (u16)affinePc;
    *(u16 *)&subOamBuffer[7].affineParameter = (u16)affinePd;
    *(u16 *)&subOamBuffer[20].affineParameter = (u16)affinePa;
    *(u16 *)&subOamBuffer[21].affineParameter = (u16)affinePb;
    *(u16 *)&subOamBuffer[22].affineParameter = (u16)affinePc;
    *(u16 *)&subOamBuffer[23].affineParameter = (u16)affinePd;
    inverseScaleFx12 = FX_Div(0x1000, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.motion.secondaryScaleFx12);
    MTX_Scale22_(drawWorkspace.reciprocalScaleMatrix.componentsFx12, inverseScaleFx12, inverseScaleFx12);
    affinePa = drawWorkspace.reciprocalScaleMatrix.componentsFx12[0] >> 4;
    affinePb = drawWorkspace.reciprocalScaleMatrix.componentsFx12[1] >> 4;
    affinePc = drawWorkspace.reciprocalScaleMatrix.componentsFx12[2] >> 4;
    affinePd = drawWorkspace.reciprocalScaleMatrix.componentsFx12[3] >> 4;
    subOamBuffer[8].affineParameter = -affinePa;
    *(u16 *)&subOamBuffer[9].affineParameter = (u16)affinePb;
    entryIndex = 0;
    *(u16 *)&subOamBuffer[10].affineParameter = (u16)affinePc;
    *(u16 *)&subOamBuffer[11].affineParameter = (u16)affinePd;
    subOamBuffer[24].affineParameter = affinePa;
    *(u16 *)&subOamBuffer[25].affineParameter = (u16)affinePb;
    *(u16 *)&subOamBuffer[26].affineParameter = (u16)affinePc;
    *(u16 *)&subOamBuffer[27].affineParameter = (u16)affinePd;
    goto cl;
bl:
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[entryIndex].statusIcons.statusCount != 0) {
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[entryIndex].statusIcons.scaleFx12 != 0) {
            inverseScaleFx12 = FX_Div(0x1000, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.slots[entryIndex].statusIcons.scaleFx12);
        } else {
            inverseScaleFx12 = 0;
        }
        MTX_Scale22_(drawWorkspace.reciprocalScaleMatrix.componentsFx12, inverseScaleFx12, inverseScaleFx12);
        matrixPaValue = drawWorkspace.reciprocalScaleMatrix.componentsFx12[0] >> 4;
        matrixPbValue = drawWorkspace.reciprocalScaleMatrix.componentsFx12[1] >> 4;
        matrixPcValue = drawWorkspace.reciprocalScaleMatrix.componentsFx12[2] >> 4;
        matrixPdValue = drawWorkspace.reciprocalScaleMatrix.componentsFx12[3] >> 4;
        slotAffineBaseEntryIndex = (entryIndex + 8) * 4;
        affineComponentEntryIndex = slotAffineBaseEntryIndex + 1;
        affinePcEntryIndex = slotAffineBaseEntryIndex + 2;
        subOamBuffer[slotAffineBaseEntryIndex].affineParameter = matrixPaValue;
        subOamBuffer[affineComponentEntryIndex].affineParameter = matrixPbValue;
        subOamBuffer[affinePcEntryIndex].affineParameter = matrixPcValue;
        affineComponentEntryIndex = slotAffineBaseEntryIndex + 3;
        subOamBuffer[affineComponentEntryIndex].affineParameter = matrixPdValue;
    }
    entryIndex++;
cl:
    if (entryIndex < 9) goto bl;
    MenuGraphics_QueueSubOam();
}
