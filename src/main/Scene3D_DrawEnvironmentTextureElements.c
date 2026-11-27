#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; } Fl;
typedef struct { u8 id; u8 p1; s16 depth; s16 minimumX, minimumY, maximumX, maximumY; } Ec;
typedef struct { Fl fl; s16 motionDeltaX, motionDeltaY, motionStepSpan, scaleXAdjustmentFx12; u8 pad[0x3c]; s16 oscillatingScaleXFx12, oscillatingScaleYFx12; } Er;
typedef struct {
    u8 id; u8 boundsGroupId; u8 textureRectIndex; u8 alpha : 5; u8 m3 : 3;
    s16 xPosition, yPosition;
    s16 vertexXY[4][2];
    u16 textureWidthPixels, textureHeightPixels;
    u16 vertexColors[4];
    s16 scaleXFx12, scaleYFx12;
    Er *motionState;
} Ee;
typedef struct { s16 viewOffsetX, viewOffsetY; u16 viewAngle; u8 alpha; u8 b7; u32 colorMode; } R;
typedef struct { u8 red, green, blue; } Cr;
typedef struct { u16 textureX, textureY; } Sp;
typedef struct { u8 pad[6]; u8 textureFormat; u8 p7[9]; u8 textureWidthSizeCode, textureHeightSizeCode; u8 p12[0x26]; u32 textureAddress; } Pt;
typedef struct {
    u8 p0[0xc];
    s16 parallaxOffsetX, parallaxOffsetY;
    u8 p10[0x2a];
    u8 elementCount;
    u8 p3b[3];
    u8 boundsGroupCount;
    u8 p3f;
    Fl fl;
    u8 p44[0x2c];
    Pt *texture;
    Ee *elements;
    u8 p78[4];
    Ec *boundsGroups;
    u32 weatherCommandDataAddress;
} S;
typedef struct { s16 vertexCoordinates[8]; u16 vertexColors[4]; s32 textureCoordinatesFx12[8]; } Q;

extern R *Scene3D_GetEnvironmentLayer(u32);
extern Cr *Scene3D_GetEnvironmentLayerColor(u32);
extern void Map_GetViewPosition(s16 *, s16 *);
extern void Graphics_SetMapRelativeViewMatrix(s32, s32, s32, s32);
extern u32 UiTexture_GetPaletteAddress(Pt *, s32);
extern Sp *UiTexture_GetRect(Pt *, u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern void *Map_GetActiveRectangleCutouts(void);
extern s32 Map_GetRectangleCutoutCount(void);
extern u32 Color_ModulateBgr555WithRgba(Cr *, u32);
extern Q *Graphics_SubtractRectsFromTexturedColorQuad(Q *, void *, s32, Q *);

#define W(a, v) (*(vu32 *)(a) = (v))

static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ W(0x40004a8, (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29)); }
static inline void G3_Translate(s32 x, s32 y, s32 z) { W(0x4000470, x); W(0x4000470, y); W(0x4000470, z); }
static inline void G3_Scale(s32 x, s32 y, s32 z) { W(0x400046c, x); W(0x400046c, y); W(0x400046c, z); }
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void Scene3D_DrawEnvironmentTextureElements(S *environmentContext)
{
    u32 vertexColor;
    Q *clippedQuad;
    u32 z;
    u32 one;
    u32 kk;
    signed long vertexIndex;
    vu32 *geometryRegisterBase;
    s32 effectiveAlpha;
    s32 textureSCoordinates[4];
    s32 textureTCoordinates[4];
    Q clippedQuads[20];
    R *environmentLayer;
    Cr *layerColor;
    s32 elementIndex;
    Q sourceQuad;
    s32 flag;
    Sp *textureRect;
    Q *clippedQuadsEnd;
    s32 boundsGroupIndex;
    Ec *boundsGroup;
    s16 scaleX, scaleY;
    s32 offsetScalePercent;
    s32 elementOffsetX, elementOffsetY;
    Ee *element;
    s16 viewX, viewY;

    if (environmentContext->weatherCommandDataAddress == 0 || environmentContext->texture == 0) {
        return;
    }
    environmentLayer = Scene3D_GetEnvironmentLayer(1);
    if (environmentLayer == 0) {
        return;
    }
    if (environmentLayer->alpha <= 1) {
        return;
    }
    Map_GetViewPosition(&viewX, &viewY);
    Graphics_SetMapRelativeViewMatrix(environmentLayer->viewOffsetX, environmentLayer->viewOffsetY, environmentLayer->viewAngle, 0);
    W(0x4000440, 3);
    W(0x4000454, 0);
    W(0x4000440, 2);
    W(0x4000444, 0);
    W(0x400046c, 0x1000);
    W(0x400046c, 0x1000);
    W(0x400046c, 0x40000);
    G3_TexImageParam(environmentContext->texture->textureFormat, 1, environmentContext->texture->textureWidthSizeCode, environmentContext->texture->textureHeightSizeCode, 0, 0, 1, environmentContext->texture->textureAddress);
    {
        u32 textureFormat = environmentContext->texture->textureFormat;
        u32 paletteAddress = UiTexture_GetPaletteAddress(environmentContext->texture, 0);
        W(0x40004ac, paletteAddress >> (4 - (textureFormat == 2)));
    }
    if (environmentContext->fl.f3) {
        flag = 0x8000;
    } else {
        flag = 0;
    }
    layerColor = Scene3D_GetEnvironmentLayerColor(1);
    boundsGroup = environmentContext->boundsGroups;
    boundsGroupIndex = 0;
    goto oc;
ob:
    offsetScalePercent = boundsGroup->depth;
    if (offsetScalePercent <= 1) {
        offsetScalePercent = 0;
    }
    offsetScalePercent = 100 - offsetScalePercent;
    elementOffsetX = (environmentContext->parallaxOffsetX * offsetScalePercent) / 100;
    elementOffsetY = (environmentContext->parallaxOffsetY * offsetScalePercent) / 100;
    element = environmentContext->elements;
    geometryRegisterBase = (vu32 *)0x4000480;
    one = 1;
    kk = 0x1000;
    elementIndex = 0;
    goto ic;
ib:
    if (element->boundsGroupId != boundsGroup->id) goto nx;
    textureRect = UiTexture_GetRect(environmentContext->texture, element->textureRectIndex);
    if (textureRect == 0) goto nx;
    effectiveAlpha = element->alpha;
    if (environmentLayer->alpha != 0x1f) {
        effectiveAlpha = (effectiveAlpha * environmentLayer->alpha) / 31;
        if (effectiveAlpha <= 0) goto nx;
    }
    W(0x4000444, 0);
    geometryRegisterBase[9] = ((flag | (environmentLayer->colorMode << 4 | 0xc0)) | ((element->boundsGroupId % 4 + 0x17) << 24) | (effectiveAlpha << 16));
    {
        s32 textureStartS = textureRect != 0 ? textureRect->textureX : 0;
        s32 textureStartT;
        textureStartS = textureStartS << 12;
        textureSCoordinates[0] = textureStartS;
        textureSCoordinates[1] = textureStartS;
        textureSCoordinates[2] = textureStartS + (element->textureWidthPixels << 12);
        textureSCoordinates[3] = textureSCoordinates[2];
        textureStartT = (textureRect != 0 ? textureRect->textureY : 0) << 12;
        textureTCoordinates[0] = textureStartT;
        textureTCoordinates[3] = textureStartT;
        textureTCoordinates[1] = textureStartT + (element->textureHeightPixels << 12);
        scaleX = element->scaleXFx12;
        scaleY = element->scaleYFx12;
        textureTCoordinates[2] = textureTCoordinates[1];
    }
    if (element->motionState != 0) {
        Er *motionState = element->motionState;
        if (motionState->fl.f1) {
            scaleX = (scaleX * motionState->oscillatingScaleXFx12) >> 12;
            scaleY = (scaleY * motionState->oscillatingScaleYFx12) >> 12;
        }
        if (motionState->fl.f0 != 0 && scaleX != 0x1000) {
            scaleX = (s16)(scaleX + motionState->scaleXAdjustmentFx12);
        }
    }
    if (environmentLayer->colorMode != 0) {
        vertexColor = (u16)(layerColor->red | (layerColor->green << 5) | (layerColor->blue << 10));
    }
    if (Map_HasActiveRectangleCutouts() == 0) {
        vertexIndex = 0;
        G3_Translate(element->xPosition + elementOffsetX, element->yPosition + elementOffsetY, boundsGroup->depth);
        G3_Scale(scaleX, scaleY, kk);
        geometryRegisterBase[0x20] = 1;
        goto vc;
    vb:
        if (environmentLayer->colorMode == 0) {
            vertexColor = Color_ModulateBgr555WithRgba(layerColor, element->vertexColors[vertexIndex]);
        }
        geometryRegisterBase[0] = vertexColor;
        geometryRegisterBase[2] = (u32)(u16)(s16)(textureSCoordinates[vertexIndex] >> 8) | ((u32)(u16)(s16)(textureTCoordinates[vertexIndex] >> 8) << 16);
        geometryRegisterBase[3] = (u16)element->vertexXY[vertexIndex][0] | ((u32)(u16)element->vertexXY[vertexIndex][1] << 16);
        geometryRegisterBase[3] = 0;
        vertexIndex++;
    vc:
        if (vertexIndex < 4) goto vb;
        geometryRegisterBase[0x21] = 0;
        goto pop;
    }
    vertexIndex = 0;
    G3_Translate(0, 0, boundsGroup->depth);
    goto sc_;
sb:
    sourceQuad.vertexCoordinates[vertexIndex] = elementOffsetX + (element->xPosition + (scaleX * element->vertexXY[vertexIndex][0]) / 4096);
    sourceQuad.vertexCoordinates[4 + vertexIndex] = elementOffsetY + (element->yPosition + (scaleY * element->vertexXY[vertexIndex][1]) / 4096);
    if (vertexIndex == 0) {
        if (sourceQuad.vertexCoordinates[vertexIndex] >= viewX + 0x100) goto sdone;
        if (sourceQuad.vertexCoordinates[4 + vertexIndex] >= viewY + 0xc0) goto sdone;
    } else if (vertexIndex == 2) {
        if (sourceQuad.vertexCoordinates[vertexIndex] <= viewX) goto sdone;
        if (sourceQuad.vertexCoordinates[4 + vertexIndex] <= viewY) goto sdone;
    }
    if (environmentLayer->colorMode == 0) {
        vertexColor = Color_ModulateBgr555WithRgba(layerColor, element->vertexColors[vertexIndex]);
    }
    sourceQuad.vertexColors[vertexIndex] = vertexColor;
    sourceQuad.textureCoordinatesFx12[vertexIndex] = textureSCoordinates[vertexIndex];
    sourceQuad.textureCoordinatesFx12[4 + vertexIndex] = textureTCoordinates[vertexIndex];
    vertexIndex++;
sc_:
    z = 0;
    if (vertexIndex < 4) goto sb;
sdone:
    if (vertexIndex == 4) {
        void *rectangleCutouts;
        s32 rectangleCutoutCount;
        clippedQuad = clippedQuads;
        rectangleCutouts = Map_GetActiveRectangleCutouts();
        rectangleCutoutCount = Map_GetRectangleCutoutCount();
        clippedQuadsEnd = Graphics_SubtractRectsFromTexturedColorQuad(&sourceQuad, rectangleCutouts, rectangleCutoutCount, clippedQuad);
        if (clippedQuadsEnd != clippedQuad) {
            geometryRegisterBase[0x20] = 1;
            do {
                vertexIndex = 0;
                goto ec_;
            eb_:
                geometryRegisterBase[0] = clippedQuad->vertexColors[vertexIndex];
                geometryRegisterBase[2] = (u32)(u16)(s16)(clippedQuad->textureCoordinatesFx12[vertexIndex] >> 8) | ((u32)(u16)(s16)(clippedQuad->textureCoordinatesFx12[4 + vertexIndex] >> 8) << 16);
                geometryRegisterBase[3] = (u16)clippedQuad->vertexCoordinates[vertexIndex] | ((u32)(u16)clippedQuad->vertexCoordinates[4 + vertexIndex] << 16);
                geometryRegisterBase[3] = z;
                vertexIndex++;
            ec_:
                if (vertexIndex < 4) goto eb_;
                clippedQuad++;
            } while (clippedQuad != clippedQuadsEnd);
            geometryRegisterBase[0x21] = 0;
        }
    }
pop:
    W(0x4000448, one);
nx:
    elementIndex++;
    element++;
ic:
    if (elementIndex < environmentContext->elementCount) goto ib;
    boundsGroupIndex++;
    boundsGroup++;
oc:
    if (boundsGroupIndex < environmentContext->boundsGroupCount) goto ob;
    W(0x4000448, 1);
}
