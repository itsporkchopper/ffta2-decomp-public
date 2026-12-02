#include "types.h"

typedef struct { s32 weatherTextureReadPending : 1; s32 weatherTextureUploadPending : 1; s32 f2 : 1; s32 f3 : 1; s32 backdropLayerFogEnabled : 1; } Scene3DBackdropEnvironmentFlags;
typedef struct { s16 viewOffsetX, viewOffsetY; u16 viewAngle; u8 alpha; u8 b7; u32 colorMode; } EnvironmentLayerPrefix;
typedef struct { u8 red, green, blue; } LayerColorRgbPrefix;
typedef struct {
    u8 p0[0x10];
    s16 minimumX, minimumY, maximumX, maximumY;
    u8 p18[0x28];
    Scene3DBackdropEnvironmentFlags environmentFlags;
    u8 p44[4];
    u8 gradientStopCount;
    u8 p49;
    u16 gradientStopPositionsFx12[8];
    u8 p5a[0];
    u16 gradientStopColorsBgr555[8];
    u8 p6a[0x16];
    u32 weatherCommandDataAddress;
    u32 backdropCommandDataAddress;
} BackdropGradientContextPrefix;
typedef struct { s16 vertexCoordinates[8]; u16 vertexColors[4]; s32 w[8]; } ColoredQuadWorkRecord;

extern EnvironmentLayerPrefix *Scene3D_GetEnvironmentLayer(u32);
extern LayerColorRgbPrefix *Scene3D_GetEnvironmentLayerColor(u32);
extern void Map_GetViewPosition(s16 *, s16 *);
extern s32 Map_GetViewScale(void);
extern void Map_GetViewBounds(s16 *);
extern void Graphics_SetMapRelativeViewMatrix(s32, s32, s32, s32);
extern s32 _s32_div_f(s32, s32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern void *Map_GetActiveRectangleCutouts(void);
extern s32 Map_GetRectangleCutoutCount(void);
extern u16 Color_ModulateBgr555WithRgba(LayerColorRgbPrefix *, u32);
extern ColoredQuadWorkRecord *Graphics_SubtractRectsFromColorQuad(ColoredQuadWorkRecord *, void *, s32, ColoredQuadWorkRecord *);

#define W(a, v) (*(vu32 *)(a) = (v))
#define PK(v) ((u32)(u16)((s32)((v) << 8) >> 16) << 16)

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_propagation off
void Scene3D_DrawBackdropGradient(BackdropGradientContextPrefix *environmentContext)
{
    s16 mapBounds[4];
    ColoredQuadWorkRecord *clippedQuadsEnd;
    ColoredQuadWorkRecord clippedQuads[20];
    s16 viewX;
    s16 viewY;
    EnvironmentLayerPrefix *backdropLayer;
    void *cutoutRectangles;
    s32 alpha;
    s32 vertexIndex;
    s32 adjustedViewScaleFx12;
    s32 gradientHeight;
    s32 gradientSegmentIndex;
    s32 gradientStopCount;
    s32 segmentTopY;
    s32 segmentBottomY;
    u32 bottomEdgeYBits;
    ColoredQuadWorkRecord gradientQuad;
    s32 viewCoverageWidth;
    u16 segmentTopColor;
    s32 viewCoverageHeight;
    u32 leftXBits;
    u32 topEdgeYBits;
    s16 leftX;
    u16 vertexColor;
    u32 rightXBits;
    u32 topLeftVertexXY;
    u32 bottomLeftVertexXY;
    s16 rightX;
    u32 bottomRightVertexXY;
    u32 topRightVertexXY;
    LayerColorRgbPrefix *layerColor;
    ColoredQuadWorkRecord *clippedQuad;

    if (environmentContext->backdropCommandDataAddress == 0) {
        return;
    }
    backdropLayer = Scene3D_GetEnvironmentLayer(2);
    if (backdropLayer == 0) {
        return;
    }
    if (backdropLayer->alpha <= 1) {
        return;
    }
    alpha = 0x1f;
    if (backdropLayer->alpha != 0x1f) {
        alpha = (0x1f * backdropLayer->alpha) / 31;
        if (alpha <= 0) {
            return;
        }
    }
    viewCoverageWidth = 0x100;
    viewCoverageHeight = 0xc0;
    adjustedViewScaleFx12 = Map_GetViewScale();
    if (adjustedViewScaleFx12 > 0 && adjustedViewScaleFx12 < 0x1000) {
        s32 horizontalFitScaleFx12;
        s32 a;
        s32 scaledMapHeight;
        Map_GetViewBounds(mapBounds);
        a = (adjustedViewScaleFx12 * (mapBounds[2] - mapBounds[0])) / 4096;
        horizontalFitScaleFx12 = 0x1000;
        if (a < 0x100) {
            horizontalFitScaleFx12 = (s32)((u32)a << 12) / 0x100;
        }
        scaledMapHeight = (adjustedViewScaleFx12 * (mapBounds[3] - mapBounds[1])) / 4096;
        a = 0x1000;
        if (scaledMapHeight < 0xc0) {
            viewCoverageWidth = (s32)((u32)scaledMapHeight << 12);
            a = viewCoverageWidth / 0xc0;
        }
        if (horizontalFitScaleFx12 < a) {
            a = (s32)((u32)adjustedViewScaleFx12 * (u32)horizontalFitScaleFx12);
        } else {
            a = (s32)((u32)adjustedViewScaleFx12 * (u32)a);
        }
        adjustedViewScaleFx12 = a / 4096;
        viewCoverageWidth = _s32_div_f(0x101000, adjustedViewScaleFx12);
        viewCoverageHeight = _s32_div_f(0xc1000, adjustedViewScaleFx12);
    }
    Graphics_SetMapRelativeViewMatrix(backdropLayer->viewOffsetX, backdropLayer->viewOffsetY, backdropLayer->viewAngle, 0);
    W(0x4000440, 3);
    W(0x4000454, 0);
    W(0x4000440, 2);
    W(0x4000444, 0);
    W(0x40004a8, 0x20000000);
    W(0x40004a4, ((environmentContext->environmentFlags.backdropLayerFogEnabled ? 0x8000 : 0) | ((backdropLayer->colorMode * 16) | 0xc0)) | (alpha << 16));
    Map_GetViewPosition(&viewX, &viewY);
    leftX = viewX;
    rightX = (s16)(leftX + viewCoverageWidth);
    gradientHeight = environmentContext->maximumY - environmentContext->minimumY;
    layerColor = Scene3D_GetEnvironmentLayerColor(2);
    gradientSegmentIndex = 0;
    goto oc;
ob:
    segmentTopY = (s32)((u32)gradientHeight * environmentContext->gradientStopPositionsFx12[gradientSegmentIndex]) >> 12;
    segmentTopY = environmentContext->minimumY + segmentTopY;
    segmentBottomY = environmentContext->minimumY + ((s32)((u32)gradientHeight * environmentContext->gradientStopPositionsFx12[gradientSegmentIndex + 1]) >> 12);
    if (gradientSegmentIndex != 0 && gradientSegmentIndex != gradientStopCount - 2) {
        if (segmentBottomY <= viewY) goto nx;
        if (segmentTopY >= viewY + viewCoverageHeight) goto nx;
    }
    if (Map_HasActiveRectangleCutouts() == 0) {
        W(0x4000500, 1);
        vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex]);
        topEdgeYBits = (u32)(u16)(s16)segmentTopY << 16;
        leftXBits = (u16)leftX;
        topLeftVertexXY = topEdgeYBits | leftXBits;
        W(0x4000480, vertexColor);
        W(0x400048c, topLeftVertexXY);
        W(0x400048c, 0);
        vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex + 1]);
        W(0x4000480, vertexColor);
        bottomEdgeYBits = (u32)(u16)(s16)segmentBottomY << 16;
        bottomLeftVertexXY = bottomEdgeYBits | leftXBits;
        W(0x400048c, bottomLeftVertexXY);
        W(0x400048c, 0);
        vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex + 1]);
        W(0x4000480, vertexColor);
        rightXBits = (u16)rightX;
        bottomRightVertexXY = bottomEdgeYBits | rightXBits;
        W(0x400048c, bottomRightVertexXY);
        W(0x400048c, 0);
        vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex]);
        W(0x4000480, vertexColor);
        topRightVertexXY = topEdgeYBits | rightXBits;
        W(0x400048c, topRightVertexXY);
        W(0x400048c, 0);
        if (gradientSegmentIndex == 0 && segmentTopY > viewY) {
            topEdgeYBits = (u16)viewY;
            W(0x400048c, (topEdgeYBits << 16) | (u16)leftX);
            W(0x400048c, 0);
            W(0x400048c, topLeftVertexXY);
            W(0x400048c, 0);
            W(0x400048c, topRightVertexXY);
            W(0x400048c, 0);
            W(0x400048c, (topEdgeYBits << 16) | (u16)rightX);
            W(0x400048c, 0);
        }
        if (gradientSegmentIndex == environmentContext->gradientStopCount - 2 && segmentBottomY < viewY + viewCoverageHeight) {
            vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex + 1]);
            W(0x4000480, vertexColor);
            W(0x400048c, bottomLeftVertexXY);
            W(0x400048c, 0);
            bottomEdgeYBits = (u16)(s16)(viewY + viewCoverageHeight);
            {
                u32 bottomFillLeftXBits = (u16)leftX;
                u32 bottomFillYBits = bottomEdgeYBits << 16;
                W(0x400048c, bottomFillLeftXBits | bottomFillYBits);
                W(0x400048c, 0);
                W(0x400048c, (u16)rightX | bottomFillYBits);
            }
            W(0x400048c, 0);
            W(0x400048c, bottomRightVertexXY);
            W(0x400048c, 0);
        }
        W(0x4000504, 0);
        goto nx;
    }
    vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex]);
    gradientQuad.vertexColors[0] = vertexColor;
    gradientQuad.vertexCoordinates[0] = leftX;
    gradientQuad.vertexCoordinates[4] = segmentTopY;
    vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex + 1]);
    gradientQuad.vertexColors[1] = vertexColor;
    gradientQuad.vertexCoordinates[1] = leftX;
    gradientQuad.vertexCoordinates[5] = segmentBottomY;
    vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex + 1]);
    gradientQuad.vertexColors[2] = vertexColor;
    gradientQuad.vertexCoordinates[2] = rightX;
    gradientQuad.vertexCoordinates[6] = segmentBottomY;
    vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex]);
    gradientQuad.vertexColors[3] = vertexColor;
    gradientQuad.vertexCoordinates[3] = rightX;
    gradientQuad.vertexCoordinates[7] = segmentTopY;
    segmentTopColor = vertexColor;
    clippedQuad = clippedQuads;
    cutoutRectangles = Map_GetActiveRectangleCutouts();
    clippedQuadsEnd = Graphics_SubtractRectsFromColorQuad(&gradientQuad, cutoutRectangles, Map_GetRectangleCutoutCount(), clippedQuads);
    W(0x4000500, 1);
    if (clippedQuadsEnd != clippedQuads) {
        do {
            vertexIndex = 0;
            goto emit_check1;
    emit_body1:
                W(0x4000480, clippedQuad->vertexColors[vertexIndex]);
                W(0x400048c, (u16)clippedQuad->vertexCoordinates[vertexIndex] | ((u32)(u16)clippedQuad->vertexCoordinates[4 + vertexIndex] << 16));
                W(0x400048c, 0);
                vertexIndex++;
    emit_check1:
            if (vertexIndex < 4) goto emit_body1;
            clippedQuad++;
        } while (clippedQuad != clippedQuadsEnd);
    }
    if (gradientSegmentIndex == 0 && segmentTopY > viewY) {
        gradientQuad.vertexColors[0] = segmentTopColor;
        gradientQuad.vertexCoordinates[0] = leftX;
        gradientQuad.vertexCoordinates[4] = viewY;
        gradientQuad.vertexColors[1] = segmentTopColor;
        gradientQuad.vertexCoordinates[1] = leftX;
        gradientQuad.vertexCoordinates[5] = segmentTopY;
        gradientQuad.vertexColors[2] = segmentTopColor;
        gradientQuad.vertexCoordinates[2] = rightX;
        gradientQuad.vertexCoordinates[6] = segmentTopY;
        gradientQuad.vertexColors[3] = segmentTopColor;
        gradientQuad.vertexCoordinates[3] = rightX;
        gradientQuad.vertexCoordinates[7] = viewY;
        clippedQuad = clippedQuads;
        cutoutRectangles = Map_GetActiveRectangleCutouts();
        clippedQuadsEnd = Graphics_SubtractRectsFromColorQuad(&gradientQuad, cutoutRectangles, Map_GetRectangleCutoutCount(), clippedQuads);
        if (clippedQuadsEnd != clippedQuads) {
            do {
                vertexIndex = 0;
                goto emit_check2;
    emit_body2:
                    W(0x4000480, clippedQuad->vertexColors[vertexIndex]);
                    W(0x400048c, (u16)clippedQuad->vertexCoordinates[vertexIndex] | ((u32)(u16)clippedQuad->vertexCoordinates[4 + vertexIndex] << 16));
                    W(0x400048c, 0);
                    vertexIndex++;
    emit_check2:
                if (vertexIndex < 4) goto emit_body2;
                clippedQuad++;
            } while (clippedQuad != clippedQuadsEnd);
        }
    }
    if (gradientSegmentIndex == environmentContext->gradientStopCount - 2 && segmentBottomY < viewY + viewCoverageHeight) {
        vertexColor = Color_ModulateBgr555WithRgba(layerColor, environmentContext->gradientStopColorsBgr555[gradientSegmentIndex + 1]);
        gradientQuad.vertexColors[0] = vertexColor;
        gradientQuad.vertexCoordinates[0] = leftX;
        gradientQuad.vertexCoordinates[4] = segmentBottomY;
        gradientQuad.vertexColors[1] = vertexColor;
        gradientQuad.vertexCoordinates[1] = leftX;
        gradientQuad.vertexCoordinates[5] = viewY + viewCoverageHeight;
        gradientQuad.vertexColors[2] = vertexColor;
        gradientQuad.vertexCoordinates[2] = rightX;
        gradientQuad.vertexCoordinates[6] = viewY + viewCoverageHeight;
        gradientQuad.vertexColors[3] = vertexColor;
        gradientQuad.vertexCoordinates[3] = rightX;
        gradientQuad.vertexCoordinates[7] = segmentBottomY;
        clippedQuad = clippedQuads;
        cutoutRectangles = Map_GetActiveRectangleCutouts();
        clippedQuadsEnd = Graphics_SubtractRectsFromColorQuad(&gradientQuad, cutoutRectangles, Map_GetRectangleCutoutCount(), clippedQuads);
        if (clippedQuadsEnd != clippedQuads) {
            do {
                vertexIndex = 0;
                goto emit_check3;
    emit_body3:
                    W(0x4000480, clippedQuad->vertexColors[vertexIndex]);
                    W(0x400048c, (u16)clippedQuad->vertexCoordinates[vertexIndex] | ((u32)(u16)clippedQuad->vertexCoordinates[4 + vertexIndex] << 16));
                    W(0x400048c, 0);
                    vertexIndex++;
    emit_check3:
                if (vertexIndex < 4) goto emit_body3;
                clippedQuad++;
            } while (clippedQuad != clippedQuadsEnd);
        }
    }
    W(0x4000504, 0);
nx:
    gradientSegmentIndex++;
oc:
    gradientStopCount = environmentContext->gradientStopCount;
    if (gradientSegmentIndex < gradientStopCount - 1) goto ob;
    W(0x4000448, 1);
}
