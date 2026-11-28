#include "types.h"
typedef struct { s16 transitionOffsetX; s16 transitionOffsetY; u32 bg1TilePairSourceAddress; u32 unitArchiveIndexBufferAddress; u8 *sharedSubResourcesEnabled; u32 unitPreviewSequenceComplete; u32 subDisplayState; u32 pad18; u32 unitResourcePreloadComplete; u8 pad20[0x28]; u32 lowerTextWaitCount; s32 cornerBlendDelayCount; } MenuGraphicsSubDisplayTransitionStateView;
typedef struct { s32 lowerTextObjectId; s32 lowerTextTransitionUsesResourceReset; s32 upperLabelTextObjectId; u8 pad[0x30]; s32 drawPreSwapSpriteGroups; s32 cornerBlendAlphaFx12; s32 cornerBlendAlphaStepFx12; } MenuGraphicsSubDisplayTextTransitionView;
typedef struct { u8 *pad[3]; u8 *spriteGroups; } MenuGraphicsSubObjSpriteGroupsPrefix;
typedef struct { s32 state; u8 pad4[0x18]; s32 bg2ImageByteOffset; s32 overlayYFx12; u32 pad24[1]; } MenuGraphicsUnitPreviewTransitionView;
typedef struct { u32 pad[0x1b8 / 4]; s32 f1b8; u32 pad2; s32 f1c0; } X0;
typedef struct { s32 componentsFx12[4]; } MenuGraphicsAffineMatrix22Fx12;
extern MenuGraphicsSubDisplayTransitionStateView gMenuGraphicsSubDisplayTransitionOffsetX;
extern u8 gMenuGraphicsSubOamAffineParameterBase[];
extern MenuGraphicsSubObjSpriteGroupsPrefix gMenuGraphicsSharedSubObjResource8LoadPrefix;
extern MenuGraphicsSubObjSpriteGroupsPrefix gMenuGraphicsSharedSubObjResource5LoadPrefix;
extern MenuGraphicsSubDisplayTextTransitionView gMenuGraphicsLowerSubDisplayTextObjectId;
extern MenuGraphicsUnitPreviewTransitionView gMenuGraphicsFirstUnitPreviewState[];
typedef struct { u8 pad0[0x20]; s32 spriteScaleFx12; u8 statusIconCount; u8 pad25[0xb]; } MenuGraphicsUnitStripAffineEntryView;
typedef struct { u8 pad6[6]; s16 affineParameter; } MenuGraphicsSubOamAffineParameterView;
extern struct {
    MenuGraphicsUnitStripAffineEntryView stripEntries[9]; u32 pad1b0[2]; s32 primarySpriteScaleFx12; u32 pad1bc; s32 secondarySpriteScaleFx12; u8 pad1c4[0x6c0 - 0x1c4];
    u8 selectedOrderPosition; u8 pad1[0x15]; u8 stripDisplayMode; u8 pad2[0x76e - 0x6d7]; u8 previewCount; u8 pad3[0x864 - 0x76f];
    u32 b0 : 1; u32 statusAndUnitDetailsFlags : 2; u32 b3 : 1; u32 stripScrollingEnabled : 1; u32 b5 : 2; u32 b7 : 1; u32 unitPreviewPresentationActive : 1; u32 stripSpriteGroupsAbsent : 1;
} gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix;
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void MTX_Scale22_(s32 *, u32, u32);
extern u8 *SubOam_GetBuffer(void);
extern void MenuGraphics_DrawSubSpriteGroup(u8 *, u32, u32, s32, u32, s32);
extern void MenuGraphics_DrawFourCornerSprites(u8 *, u32, u32, s32, u32);
extern void Bg_SetSubScroll(s32, s32, s32);
extern s32 Obj_GetTileTextMessageId(s32);
extern s32 Obj_GetTileTextSubBgLayer(s32);
extern void MenuGraphics_CreateLowerSubDisplayText(s32, s32);
extern void MenuGraphics_DestroyLowerSubDisplayTextIfValid(s32 *);
extern void MenuGraphics_UploadLowerSubDisplayTextTilemap(void);
extern void MenuGraphics_UploadSubObjPaletteWithConditionalRelease(void);
extern void DC_FlushRange(u8 *, u32);
extern void GXS_LoadOAM(u8 *, u32, u32);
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
#define HU(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
void MenuGraphics_DrawAndAdvanceSubDisplayTransitions(void)
{
    struct { u32 previousLowerTextObjectId; MenuGraphicsAffineMatrix22Fx12 reciprocalScaleMatrix; MenuGraphicsAffineMatrix22Fx12 restoredIdentityMatrix; MenuGraphicsAffineMatrix22Fx12 replacementIdentityMatrix; MenuGraphicsAffineMatrix22Fx12 defaultIdentityMatrix; } drawWorkspace;
    s32 inverseScaleFx12;
    s32 entryIndex;
    u8 *subOamBuffer;
    s16 affinePa, affinePd, affinePc, affinePb;
    s32 slotAffineBaseEntryIndex, affineComponentEntryIndex, affinePcEntryIndex, k3;
    s32 lowerTextMessageId;
    s32 matrixPdValue, matrixPcValue, matrixPbValue, matrixPaValue;
    s32 blendAlphaStepFx12, currentBlendAlphaFx12, nextBlendAlphaFx12, previewSpriteX;
    s32 matrixComponentFx12;
    s32 restoreAffinePd, restoreAffinePc, restoreAffinePb, restoreAffinePa;
    vu16 *vcountRegister;
    MenuGraphicsUnitPreviewTransitionView *previewState;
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
        *(volatile s16 *)(gMenuGraphicsSubOamAffineParameterBase + 6) = drawWorkspace.defaultIdentityMatrix.componentsFx12[0] >> 4;
        *(volatile s16 *)(gMenuGraphicsSubOamAffineParameterBase + 0xe) = drawWorkspace.defaultIdentityMatrix.componentsFx12[1] >> 4;
        *(volatile s16 *)(gMenuGraphicsSubOamAffineParameterBase + 0x16) = drawWorkspace.defaultIdentityMatrix.componentsFx12[2] >> 4;
        *(volatile s16 *)(gMenuGraphicsSubOamAffineParameterBase + 0x1e) = *(volatile s32 *)&drawWorkspace.defaultIdentityMatrix.componentsFx12[3] >> 4;
        break;
    case 1:
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x18, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x60), -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY);
        break;
    case 2:
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x18, 0x80, 0x60, -1, 3, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x28, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0xec), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x40), -1, 2, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x60), -1, 2, -1);
        break;
    case 3:
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x18, 0x80, 0x60, -1, 3, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x28, 0xec, 0x40, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups, 0x80, 0x60, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 8, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x60), -1, 3, -1);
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
                        H(SubOam_GetBuffer(), 0x86) = matrixPaValue;
                        H(SubOam_GetBuffer(), 0x8e) = matrixPbValue;
                        H(SubOam_GetBuffer(), 0x96) = matrixPcValue;
                        H(SubOam_GetBuffer(), 0x9e) = matrixPdValue;
                        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups + 0x68, 0xec, 0x40, -1, 1, -1);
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
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x18, 0x80, 0x60, -1, 3, -1);
        }
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x28, 0xec, 0x40, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups, 0x80, 0x60, -1, 1, -1);
        if (gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextTransitionUsesResourceReset == 0) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 8, 0x80, 0x60, -1, 3, -1);
        }
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x10, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), 0x60, -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX, 0);
        break;
    case 5:
        if (gMenuGraphicsLowerSubDisplayTextObjectId.drawPreSwapSpriteGroups != 0) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x18, 0x80, 0x60, -1, 3, -1);
            if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x28, 0xec, 0x40, -1, 1, -1);
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups, 0x80, 0x60, -1, 1, -1);
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 8, 0x80, 0x60, -1, 3, -1);
            }
            if (gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId != -1) {
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x10, 0x80, 0x60, -1, 3, -1);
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
                        H(SubOam_GetBuffer(), 0x86) = restoreAffinePa;
                        H(SubOam_GetBuffer(), 0x8e) = restoreAffinePb;
                        H(SubOam_GetBuffer(), 0x96) = restoreAffinePc;
                        H(SubOam_GetBuffer(), 0x9e) = restoreAffinePd;
                        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups + 0x68, 0xec, 0x40, -1, 1, -1);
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
        MenuGraphics_DrawFourCornerSprites(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x20, 0x60, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x7c), 3, (gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 >> 12) & 0xff);
        if (gMenuGraphicsLowerSubDisplayTextObjectId.drawPreSwapSpriteGroups == 0 && gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.spriteGroups + 0x28, 0xec, 0x40, -1, 1, -1);
        }
        break;
    case 6:
        if (gMenuGraphicsSubDisplayTransitionOffsetX.unitResourcePreloadComplete != 0) {
            entryIndex = 0;
            goto c6;
        b6:
            previewState = &gMenuGraphicsFirstUnitPreviewState[entryIndex];
            previewSpriteX = entryIndex * 0x28;
            if (*(s32 *)((u8 *)previewState) == 6) {
                previewSpriteX += 0x1c;
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups + 0x238, (s16)previewSpriteX, ((s32)((u32)previewState->overlayYFx12 << 4)) >> 16, -1, 2, -1);
            }
            entryIndex++;
        c6:
            if (entryIndex < gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.previewCount) goto b6;
        } else if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups + 0x68, 0xec, 0x40, -1, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b7 == 0 ? 1 : 3, -1);
        }
        break;
    case 7:
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b3 * gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripScrollingEnabled != 0) {
            if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripDisplayMode != 0) {
                { u8 *leftNavigationSpriteGroup = gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups + 0x178; MenuGraphics_DrawSubSpriteGroup(leftNavigationSpriteGroup, 0x60, 0xa9, -1, 1, -1); }
                { u8 *rightNavigationSpriteGroup = gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups + 0x180; MenuGraphics_DrawSubSpriteGroup(rightNavigationSpriteGroup, 0x90, 0xa9, -1, 1, -1); }
            } else {
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition != 1) {
                    { u8 *leftNavigationSpriteGroup = gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups + 0x178; MenuGraphics_DrawSubSpriteGroup(leftNavigationSpriteGroup, 0x60, 0xa9, -1, 1, -1); }
                }
                if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.selectedOrderPosition != 0x14) {
                    { u8 *rightNavigationSpriteGroup = gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups + 0x180; MenuGraphics_DrawSubSpriteGroup(rightNavigationSpriteGroup, 0x90, 0xa9, -1, 1, -1); }
                }
            }
        }
        if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.spriteGroups + 0x68, 0xec, 0x40, -1, 3, -1);
        }
        MenuGraphics_DrawUnitStripAndPreviews();
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.b0 == 1 && gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripSpriteGroupsAbsent == 0) {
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
    H(subOamBuffer, 6) = -H(gMenuGraphicsSubOamAffineParameterBase, 6);
    H(subOamBuffer, 0xe) = H(gMenuGraphicsSubOamAffineParameterBase, 0xe);
    H(subOamBuffer, 0x16) = H(gMenuGraphicsSubOamAffineParameterBase, 0x16);
    H(subOamBuffer, 0x1e) = H(gMenuGraphicsSubOamAffineParameterBase, 0x1e);
    H(subOamBuffer, 0x86) = H(gMenuGraphicsSubOamAffineParameterBase, 6);
    H(subOamBuffer, 0x8e) = H(gMenuGraphicsSubOamAffineParameterBase, 0xe);
    H(subOamBuffer, 0x96) = H(gMenuGraphicsSubOamAffineParameterBase, 0x16);
    H(subOamBuffer, 0x9e) = H(gMenuGraphicsSubOamAffineParameterBase, 0x1e);
    inverseScaleFx12 = FX_Div(0x1000, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.primarySpriteScaleFx12);
    MTX_Scale22_(drawWorkspace.reciprocalScaleMatrix.componentsFx12, inverseScaleFx12, inverseScaleFx12);
    matrixComponentFx12 = drawWorkspace.reciprocalScaleMatrix.componentsFx12[0]; affinePa = matrixComponentFx12 >> 4;
    matrixComponentFx12 = drawWorkspace.reciprocalScaleMatrix.componentsFx12[1]; affinePb = matrixComponentFx12 >> 4;
    matrixComponentFx12 = drawWorkspace.reciprocalScaleMatrix.componentsFx12[2]; affinePc = matrixComponentFx12 >> 4;
    matrixComponentFx12 = drawWorkspace.reciprocalScaleMatrix.componentsFx12[3]; affinePd = matrixComponentFx12 >> 4;
    H(subOamBuffer, 0x26) = -affinePa;
    HU(subOamBuffer, 0x2e) = (u16)affinePb;
    HU(subOamBuffer, 0x36) = (u16)affinePc;
    HU(subOamBuffer, 0x3e) = (u16)affinePd;
    HU(subOamBuffer, 0xa6) = (u16)affinePa;
    HU(subOamBuffer, 0xae) = (u16)affinePb;
    HU(subOamBuffer, 0xb6) = (u16)affinePc;
    HU(subOamBuffer, 0xbe) = (u16)affinePd;
    inverseScaleFx12 = FX_Div(0x1000, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.secondarySpriteScaleFx12);
    MTX_Scale22_(drawWorkspace.reciprocalScaleMatrix.componentsFx12, inverseScaleFx12, inverseScaleFx12);
    affinePa = drawWorkspace.reciprocalScaleMatrix.componentsFx12[0] >> 4;
    affinePb = drawWorkspace.reciprocalScaleMatrix.componentsFx12[1] >> 4;
    affinePc = drawWorkspace.reciprocalScaleMatrix.componentsFx12[2] >> 4;
    affinePd = drawWorkspace.reciprocalScaleMatrix.componentsFx12[3] >> 4;
    H(subOamBuffer, 0x46) = -affinePa;
    HU(subOamBuffer, 0x4e) = (u16)affinePb;
    entryIndex = 0;
    HU(subOamBuffer, 0x56) = (u16)affinePc;
    HU(subOamBuffer, 0x5e) = (u16)affinePd;
    H(subOamBuffer, 0xc6) = affinePa;
    HU(subOamBuffer, 0xce) = (u16)affinePb;
    HU(subOamBuffer, 0xd6) = (u16)affinePc;
    HU(subOamBuffer, 0xde) = (u16)affinePd;
    goto cl;
bl:
    if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[entryIndex].statusIconCount != 0) {
        if (gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[entryIndex].spriteScaleFx12 != 0) {
            inverseScaleFx12 = FX_Div(0x1000, gMenuGraphicsFirstUnitStripSlotUnitAndMotionPrefix.stripEntries[entryIndex].spriteScaleFx12);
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
        ((MenuGraphicsSubOamAffineParameterView *)subOamBuffer)[slotAffineBaseEntryIndex].affineParameter = matrixPaValue;
        ((MenuGraphicsSubOamAffineParameterView *)subOamBuffer)[affineComponentEntryIndex].affineParameter = matrixPbValue;
        ((MenuGraphicsSubOamAffineParameterView *)subOamBuffer)[affinePcEntryIndex].affineParameter = matrixPcValue;
        affineComponentEntryIndex = slotAffineBaseEntryIndex + 3;
        ((MenuGraphicsSubOamAffineParameterView *)subOamBuffer)[affineComponentEntryIndex].affineParameter = matrixPdValue;
    }
    entryIndex++;
cl:
    if (entryIndex < 9) goto bl;
    MenuGraphics_QueueSubOam();
}
