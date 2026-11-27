#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 pad9;
    u8 colorMode;
    u8 shapeCode;
    u8 sizeCode;
    u8 paletteBank;
    u16 attribute2Base;
} EfxOamSpritePartView;

typedef struct {
    u8 partCount;
    u8 pad1[3];
    EfxOamSpritePartView *parts;
} EfxOamSpriteFrameView;

typedef struct {
    u8 pad[0x14];
    EfxOamSpriteFrameView *frames;
} EfxOamSpriteResourceView;

typedef struct {
    u8 pad[0x150];
    u8 paletteResourceKey;
    u8 oamSpriteResourceKey;
    u8 pad2[6];
    EfxOamSpriteResourceView *oamSpriteResource;
} EfxOamElementResourceView;

typedef struct {
    u8 elementKind;
    u8 pad1[7];
    u32 transformMatrixAddress;
    u8 pad2[4];
    EfxOamElementResourceView *resourceParameters;
    u8 pad3[0xf8 - 0x14];
    u32 rotationZIndex;
    u8 padfc[4];
    s32 scaleXFx12;
    s32 scaleYFx12;
    u8 pad4[0x1f8 - 0x108];
    s32 drawPositionXFx12;
    s32 drawPositionYFx12;
    u8 pad5[0x208 - 0x200];
    EfxOamSpriteFrameView *spriteFrame;
    u8 pad6[4];
    s32 blendCoefficientA;
    s32 blendCoefficientB;
} EfxOamElementDrawView;

typedef struct { u32 attributes01; u16 attribute2; } EfxOamAttributeEntryView;

extern u32 gEfxOamSpriteDrawingEnabled;
extern const s16 gFxSinCosFirstQuadrantView[];
extern s32 DualScreen3D_IsEnabled(void);
extern s32 DualScreen3D_GetSwapParity(void);
extern void DualScreen3D_SetHBlankLayerSplitMode(s32 a);
extern s32 Map_IsLoaded(void);
extern void Map_GetViewPosition(s16 *a, s16 *b);
extern void G2x_SetBlendAlpha_(u32 a, s32 b, s32 c, s32 d, s32 e);
extern u32 Oam_PackShapeAndSize(u32 a, u32 b);
extern u32 Oam_PackTransformFlags(u32 a, u32 b, u32 c, u32 d);
extern void Oam_AppendEffectEntry(EfxOamAttributeEntryView *o);
extern void Oam_SetEffectAffineParameters(s32 *m);
extern s32 FX_Div(s32 a, s32 b);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void EfxElement_DrawOamSprites(EfxOamElementDrawView *o)
{
    s32 inverseScaleRotationMatrixFx12[4];
    EfxOamAttributeEntryView oam;
    s16 viewX, viewY;
    EfxOamElementResourceView *p;
    EfxOamSpriteResourceView *q;
    EfxOamSpriteFrameView *spriteFrame;
    s16 ox, oy;
    s16 ax, ay;
    s32 partIndex;

    if (o->elementKind == 0) {
        return;
    }
    p = o->resourceParameters;
    if (p->paletteResourceKey == 0 || p->oamSpriteResourceKey == 0) {
        return;
    }
    if (gEfxOamSpriteDrawingEnabled == 0) {
        return;
    }
    ox = (o->drawPositionXFx12 * 100) / 4096;
    oy = (-o->drawPositionYFx12 * 100) / 4096;
    ax = 0;
    ay = 0;
    q = p->oamSpriteResource;
    if (o->transformMatrixAddress != 0) {
        if (DualScreen3D_IsEnabled() == 0) {
            viewX = 0;
            viewY = 0;
            if (Map_IsLoaded() != 0) {
                Map_GetViewPosition(&viewX, &viewY);
            }
            ax = (s16)-viewX;
            ay = (s16)-viewY;
        } else {
            ax = 0x80;
            ay = 0x60;
        }
    }
    G2x_SetBlendAlpha_(0x4000050, 0, 9, o->blendCoefficientA, o->blendCoefficientB);
    spriteFrame = o->spriteFrame;
    if (spriteFrame == 0) {
        spriteFrame = q->frames;
    }
    partIndex = 0;
    goto cond;
body:
    {
        EfxOamSpritePartView *it = &spriteFrame->parts[partIndex];
        u32 a6;
        u32 a7;
        s32 dx;
        s32 dy;
        s32 x, y;
        a6 = Oam_PackShapeAndSize(it->shapeCode, it->sizeCode);
        a7 = Oam_PackTransformFlags(it->f4, it->f6, it->f7, it->f8);
        dx = 0;
        dy = 0;
        if (spriteFrame->partCount == 4 && a6 == 0xc0000000) {
            s32 hx, hy;
            switch (partIndex) {
            case 0:
                dx = (s16)(((0x1000 - o->scaleXFx12) << 5) >> 12);
                dy = (s16)(((0x1000 - o->scaleYFx12) << 5) >> 12);
                break;
            case 1:
                dx = (s16)((-((0x1000 - o->scaleXFx12) << 5)) >> 12);
                dy = (s16)(((0x1000 - o->scaleYFx12) << 5) >> 12);
                break;
            case 2:
                dx = (s16)(((0x1000 - o->scaleXFx12) << 5) >> 12);
                dy = (s16)((-((0x1000 - o->scaleYFx12) << 5)) >> 12);
                break;
            case 3:
                dx = (s16)((-((0x1000 - o->scaleXFx12) << 5)) >> 12);
                dy = (s16)((-((0x1000 - o->scaleYFx12) << 5)) >> 12);
                break;
            }
        }
        x = ax + (dx + (it->x + ox));
        y = ay + (dy + (it->y + oy));
        if (DualScreen3D_IsEnabled() != 0) {
            if (y >= 0xc0) {
                goto next;
            }
            if (y >= 0) {
                if (DualScreen3D_GetSwapParity() == 0) {
                    goto next;
                }
                if (y >= 0x80) {
                    DualScreen3D_SetHBlankLayerSplitMode(3);
                } else {
                    DualScreen3D_SetHBlankLayerSplitMode(0);
                }
            } else if (DualScreen3D_GetSwapParity() == 0) {
                y += 0xc0;
                if (y >= 0x80) {
                    DualScreen3D_SetHBlankLayerSplitMode(1);
                } else if (y <= 0) {
                    DualScreen3D_SetHBlankLayerSplitMode(2);
                } else {
                    DualScreen3D_SetHBlankLayerSplitMode(0);
                }
            } else {
                if (y < -128) {
                    goto next;
                }
                DualScreen3D_SetHBlankLayerSplitMode(4);
            }
        }
        {
            u32 ang;
            s32 k;
            u32 fa, fe, fd;
            s32 idx;
            s32 sn, cs;
            fd = it->paletteBank;
            fe = it->attribute2Base;
            fa = it->colorMode;
            switch (a7) {
            case 0x100:
            case 0x300:
                oam.attributes01 = (y & 0xff) | (fa << 13) | 0x400 | a6 | ((x & 0x1ff) << 16) | a7;
                break;
            default:
                oam.attributes01 = (y & 0xff) | (fa << 13) | 0x400 | a6 | ((x & 0x1ff) << 16) | a7;
                break;
            }
            oam.attribute2 = fe | (fd << 12);
            Oam_AppendEffectEntry(&oam);
            ang = o->rotationZIndex;
            idx = ((u16)ang) >> 4;
            k = idx * 2;
            sn = *(s16 *)((u8 *)gFxSinCosFirstQuadrantView + k * 2);
            cs = *(s16 *)((u8 *)gFxSinCosFirstQuadrantView + (k + 1) * 2);
            inverseScaleRotationMatrixFx12[0] = FX_Div(cs, o->scaleXFx12);
            inverseScaleRotationMatrixFx12[1] = FX_Div(sn, o->scaleXFx12);
            inverseScaleRotationMatrixFx12[2] = FX_Div(-sn, o->scaleYFx12);
            inverseScaleRotationMatrixFx12[3] = FX_Div(cs, o->scaleYFx12);
            Oam_SetEffectAffineParameters(inverseScaleRotationMatrixFx12);
        }
    }
next:
    partIndex++;
cond:
    if (partIndex < spriteFrame->partCount) goto body;
}
