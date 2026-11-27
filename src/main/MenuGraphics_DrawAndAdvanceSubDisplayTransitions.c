#include "types.h"
typedef struct { s16 transitionOffsetX; s16 transitionOffsetY; u32 f4; u32 f8; u8 *fc; u32 f10; u32 subDisplayState; u32 pad18; u32 f1c; u8 pad20[0x28]; u32 lowerTextWaitCount; s32 cornerBlendDelayCount; } S;
typedef struct { s32 lowerTextObjectId; s32 f4; s32 upperLabelTextObjectId; u8 pad[0x30]; s32 f3c; s32 cornerBlendAlphaFx12; s32 cornerBlendAlphaStepFx12; } D;
typedef struct { u8 *pad[3]; u8 *fc; } P;
typedef struct { s32 f0; u8 pad4[0x18]; s32 f1c; s32 f20; u32 pad24[1]; } E28;
typedef struct { u32 pad[0x1b8 / 4]; s32 f1b8; u32 pad2; s32 f1c0; } X0;
typedef struct { s32 q[4]; } V4;
extern S gMenuGraphicsSubDisplayTransitionOffsetX;
extern u8 data_021301cc[];
extern P gMenuGraphicsSharedSubObjResource8LoadPrefix;
extern P gMenuGraphicsSharedSubObjResource5LoadPrefix;
extern D gMenuGraphicsLowerSubDisplayTextObjectId;
extern E28 gMenuGraphicsFirstUnitPreviewState[];
typedef struct { u8 pad0[0x20]; s32 f20; u8 f24; u8 pad25[0xb]; } E30;
typedef struct { u8 pad6[6]; s16 h; } Q8;
extern struct {
    E30 e[9]; u32 pad1b0[2]; s32 f1b8; u32 pad1bc; s32 f1c0; u8 pad1c4[0x6c0 - 0x1c4];
    u8 f6c0; u8 pad1[0x15]; u8 f6d6; u8 pad2[0x76e - 0x6d7]; u8 f76e; u8 pad3[0x864 - 0x76f];
    u32 b0 : 1; u32 b1 : 2; u32 b3 : 1; u32 b4 : 1; u32 b5 : 2; u32 b7 : 1; u32 b8 : 1; u32 b9 : 1;
} data_02130510;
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
    struct { u32 sp8; V4 vt; V4 vb; V4 vc; V4 ve; } drawWorkspace;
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
    E28 *previewState;
    SubOam_ClearRange(0, -1);
    if (gMenuGraphicsSubDisplayTransitionOffsetX.fc == 0) {
        MenuGraphics_QueueSubOam();
        return;
    }
    switch (gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState) {
    case 0:
    case 12:
    case 13:
        MTX_Scale22_(drawWorkspace.ve.q, 0x1000, 0x1000);
        *(volatile s16 *)(data_021301cc + 6) = drawWorkspace.ve.q[0] >> 4;
        *(volatile s16 *)(data_021301cc + 0xe) = drawWorkspace.ve.q[1] >> 4;
        *(volatile s16 *)(data_021301cc + 0x16) = drawWorkspace.ve.q[2] >> 4;
        *(volatile s16 *)(data_021301cc + 0x1e) = *(volatile s32 *)&drawWorkspace.ve.q[3] >> 4;
        break;
    case 1:
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x18, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x60), -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY);
        break;
    case 2:
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x18, 0x80, 0x60, -1, 3, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x28, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0xec), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x40), -1, 2, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x60), -1, 2, -1);
        break;
    case 3:
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x18, 0x80, 0x60, -1, 3, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x28, 0xec, 0x40, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc, 0x80, 0x60, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 8, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x60), -1, 3, -1);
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
                    drawWorkspace.sp8 = gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId;
                    MenuGraphics_CreateLowerSubDisplayText(1, lowerTextMessageId);
                    MenuGraphics_DestroyLowerSubDisplayTextIfValid((s32 *)&drawWorkspace.sp8);
                    if (gMenuGraphicsLowerSubDisplayTextObjectId.f4 == 0) {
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
                        MTX_Scale22_(drawWorkspace.vc.q, 0x1000, 0x1000);
                        matrixPaValue = drawWorkspace.vc.q[0] >> 4;
                        matrixPbValue = drawWorkspace.vc.q[1] >> 4;
                        matrixPcValue = drawWorkspace.vc.q[2] >> 4;
                        matrixPdValue = drawWorkspace.vc.q[3] >> 4;
                        H(SubOam_GetBuffer(), 0x86) = matrixPaValue;
                        H(SubOam_GetBuffer(), 0x8e) = matrixPbValue;
                        H(SubOam_GetBuffer(), 0x96) = matrixPcValue;
                        H(SubOam_GetBuffer(), 0x9e) = matrixPdValue;
                        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.fc + 0x68, 0xec, 0x40, -1, 1, -1);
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
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f4 == 0) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x18, 0x80, 0x60, -1, 3, -1);
        }
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x28, 0xec, 0x40, -1, 1, -1);
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc, 0x80, 0x60, -1, 1, -1);
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f4 == 0) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 8, 0x80, 0x60, -1, 3, -1);
        }
        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x10, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX + 0x80), 0x60, -1, 3, -1);
        Bg_SetSubScroll(2, (s16)-gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetX, 0);
        break;
    case 5:
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f3c != 0) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x18, 0x80, 0x60, -1, 3, -1);
            if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x28, 0xec, 0x40, -1, 1, -1);
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc, 0x80, 0x60, -1, 1, -1);
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 8, 0x80, 0x60, -1, 3, -1);
            }
            if (gMenuGraphicsLowerSubDisplayTextObjectId.lowerTextObjectId != -1) {
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x10, 0x80, 0x60, -1, 3, -1);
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
                    gMenuGraphicsLowerSubDisplayTextObjectId.f3c = 0;
                } else if (nextBlendAlphaFx12 < 0) {
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 = 0;
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaStepFx12 = 0;
                w2:
                    if ((s32)*(vu16 *)0x4000006 < 0x60) goto w2;
                    if ((s32)*(vu16 *)0x4000006 > 0x96) goto w2;
                    MenuGraphics_UploadRetainedSubObjPixels();
                    if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
                        MTX_Scale22_(drawWorkspace.vb.q, 0x1000, 0x1000);
                        restoreAffinePa = drawWorkspace.vb.q[0] >> 4;
                        restoreAffinePb = drawWorkspace.vb.q[1] >> 4;
                        restoreAffinePc = drawWorkspace.vb.q[2] >> 4;
                        restoreAffinePd = drawWorkspace.vb.q[3] >> 4;
                        H(SubOam_GetBuffer(), 0x86) = restoreAffinePa;
                        H(SubOam_GetBuffer(), 0x8e) = restoreAffinePb;
                        H(SubOam_GetBuffer(), 0x96) = restoreAffinePc;
                        H(SubOam_GetBuffer(), 0x9e) = restoreAffinePd;
                        MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.fc + 0x68, 0xec, 0x40, -1, 1, -1);
                        DC_FlushRange(SubOam_GetBuffer(), 0x400);
                        GXS_LoadOAM(SubOam_GetBuffer(), 0, 0x400);
                    }
                    MenuGraphics_UploadRetainedSubObjPalette();
                    MenuGraphics_InitializeState();
                    gMenuGraphicsSubDisplayTransitionOffsetX.subDisplayState = 6;
                    gMenuGraphicsSubDisplayTransitionOffsetX.cornerBlendDelayCount = 0;
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 = 0x1000;
                    gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaStepFx12 = 0x1999;
                    gMenuGraphicsLowerSubDisplayTextObjectId.f3c = 1;
                    break;
                }
            }
        }
        MenuGraphics_DrawFourCornerSprites(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x20, 0x60, (s16)(gMenuGraphicsSubDisplayTransitionOffsetX.transitionOffsetY + 0x7c), 3, (gMenuGraphicsLowerSubDisplayTextObjectId.cornerBlendAlphaFx12 >> 12) & 0xff);
        if (gMenuGraphicsLowerSubDisplayTextObjectId.f3c == 0 && gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource8LoadPrefix.fc + 0x28, 0xec, 0x40, -1, 1, -1);
        }
        break;
    case 6:
        if (gMenuGraphicsSubDisplayTransitionOffsetX.f1c != 0) {
            entryIndex = 0;
            goto c6;
        b6:
            previewState = &gMenuGraphicsFirstUnitPreviewState[entryIndex];
            previewSpriteX = entryIndex * 0x28;
            if (*(s32 *)((u8 *)previewState) == 6) {
                previewSpriteX += 0x1c;
                MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.fc + 0x238, (s16)previewSpriteX, ((s32)((u32)previewState->f20 << 4)) >> 16, -1, 2, -1);
            }
            entryIndex++;
        c6:
            if (entryIndex < data_02130510.f76e) goto b6;
        } else if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.fc + 0x68, 0xec, 0x40, -1, data_02130510.b7 == 0 ? 1 : 3, -1);
        }
        break;
    case 7:
        if (data_02130510.b3 * data_02130510.b4 != 0) {
            if (data_02130510.f6d6 != 0) {
                { u8 *q = gMenuGraphicsSharedSubObjResource5LoadPrefix.fc + 0x178; MenuGraphics_DrawSubSpriteGroup(q, 0x60, 0xa9, -1, 1, -1); }
                { u8 *q = gMenuGraphicsSharedSubObjResource5LoadPrefix.fc + 0x180; MenuGraphics_DrawSubSpriteGroup(q, 0x90, 0xa9, -1, 1, -1); }
            } else {
                if (data_02130510.f6c0 != 1) {
                    { u8 *q = gMenuGraphicsSharedSubObjResource5LoadPrefix.fc + 0x178; MenuGraphics_DrawSubSpriteGroup(q, 0x60, 0xa9, -1, 1, -1); }
                }
                if (data_02130510.f6c0 != 0x14) {
                    { u8 *q = gMenuGraphicsSharedSubObjResource5LoadPrefix.fc + 0x180; MenuGraphics_DrawSubSpriteGroup(q, 0x90, 0xa9, -1, 1, -1); }
                }
            }
        }
        if (gMenuGraphicsLowerSubDisplayTextObjectId.upperLabelTextObjectId != -1) {
            MenuGraphics_DrawSubSpriteGroup(gMenuGraphicsSharedSubObjResource5LoadPrefix.fc + 0x68, 0xec, 0x40, -1, 3, -1);
        }
        MenuGraphics_DrawUnitStripAndPreviews();
        if (data_02130510.b0 == 1 && data_02130510.b9 == 0) {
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
    H(subOamBuffer, 6) = -H(data_021301cc, 6);
    H(subOamBuffer, 0xe) = H(data_021301cc, 0xe);
    H(subOamBuffer, 0x16) = H(data_021301cc, 0x16);
    H(subOamBuffer, 0x1e) = H(data_021301cc, 0x1e);
    H(subOamBuffer, 0x86) = H(data_021301cc, 6);
    H(subOamBuffer, 0x8e) = H(data_021301cc, 0xe);
    H(subOamBuffer, 0x96) = H(data_021301cc, 0x16);
    H(subOamBuffer, 0x9e) = H(data_021301cc, 0x1e);
    inverseScaleFx12 = FX_Div(0x1000, data_02130510.f1b8);
    MTX_Scale22_(drawWorkspace.vt.q, inverseScaleFx12, inverseScaleFx12);
    matrixComponentFx12 = drawWorkspace.vt.q[0]; affinePa = matrixComponentFx12 >> 4;
    matrixComponentFx12 = drawWorkspace.vt.q[1]; affinePb = matrixComponentFx12 >> 4;
    matrixComponentFx12 = drawWorkspace.vt.q[2]; affinePc = matrixComponentFx12 >> 4;
    matrixComponentFx12 = drawWorkspace.vt.q[3]; affinePd = matrixComponentFx12 >> 4;
    H(subOamBuffer, 0x26) = -affinePa;
    HU(subOamBuffer, 0x2e) = (u16)affinePb;
    HU(subOamBuffer, 0x36) = (u16)affinePc;
    HU(subOamBuffer, 0x3e) = (u16)affinePd;
    HU(subOamBuffer, 0xa6) = (u16)affinePa;
    HU(subOamBuffer, 0xae) = (u16)affinePb;
    HU(subOamBuffer, 0xb6) = (u16)affinePc;
    HU(subOamBuffer, 0xbe) = (u16)affinePd;
    inverseScaleFx12 = FX_Div(0x1000, data_02130510.f1c0);
    MTX_Scale22_(drawWorkspace.vt.q, inverseScaleFx12, inverseScaleFx12);
    affinePa = drawWorkspace.vt.q[0] >> 4;
    affinePb = drawWorkspace.vt.q[1] >> 4;
    affinePc = drawWorkspace.vt.q[2] >> 4;
    affinePd = drawWorkspace.vt.q[3] >> 4;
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
    if (data_02130510.e[entryIndex].f24 != 0) {
        if (data_02130510.e[entryIndex].f20 != 0) {
            inverseScaleFx12 = FX_Div(0x1000, data_02130510.e[entryIndex].f20);
        } else {
            inverseScaleFx12 = 0;
        }
        MTX_Scale22_(drawWorkspace.vt.q, inverseScaleFx12, inverseScaleFx12);
        matrixPaValue = drawWorkspace.vt.q[0] >> 4;
        matrixPbValue = drawWorkspace.vt.q[1] >> 4;
        matrixPcValue = drawWorkspace.vt.q[2] >> 4;
        matrixPdValue = drawWorkspace.vt.q[3] >> 4;
        slotAffineBaseEntryIndex = (entryIndex + 8) * 4;
        affineComponentEntryIndex = slotAffineBaseEntryIndex + 1;
        affinePcEntryIndex = slotAffineBaseEntryIndex + 2;
        ((Q8 *)subOamBuffer)[slotAffineBaseEntryIndex].h = matrixPaValue;
        ((Q8 *)subOamBuffer)[affineComponentEntryIndex].h = matrixPbValue;
        ((Q8 *)subOamBuffer)[affinePcEntryIndex].h = matrixPcValue;
        affineComponentEntryIndex = slotAffineBaseEntryIndex + 3;
        ((Q8 *)subOamBuffer)[affineComponentEntryIndex].h = matrixPdValue;
    }
    entryIndex++;
cl:
    if (entryIndex < 9) goto bl;
    MenuGraphics_QueueSubOam();
}
