#include "types.h"

typedef struct { s16 minimumX, minimumY, maximumX, maximumY; } GraphicsCutoutRectangleView;
typedef struct { s16 vertex0X, vertex1X, vertex2X, vertex3X, vertex0Y, vertex1Y, vertex2Y, vertex3Y; u16 vertex0ColorRgb555, vertex1ColorRgb555, vertex2ColorRgb555, vertex3ColorRgb555; u32 w0, w1, w2, w3, w4, w5, w6, w7; } GraphicsSplitColorQuadView;

extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern u32 Color_InterpolateRgb555(s32 startColor, s32 endColor, s32 interpolationSpan, s32 interpolationOffset);
extern GraphicsSplitColorQuadView *Graphics_SubtractRectsFromColorQuad(GraphicsSplitColorQuadView *inputQuad, GraphicsCutoutRectangleView *cutoutRectangles, s32 cutoutRectangleCount, GraphicsSplitColorQuadView *outputCursor);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_propagation off
GraphicsSplitColorQuadView *Graphics_SubtractRectsFromColorQuad(GraphicsSplitColorQuadView *inputQuad, GraphicsCutoutRectangleView *cutoutRectangles, s32 cutoutRectangleCount, GraphicsSplitColorQuadView *outputCursor)
{
    s32 interpolationSpan;
    s32 splitOffset;
    s16 cutoutMinimumX;
    s16 cutoutMinimumY;
    s16 cutoutMaximumX;
    GraphicsSplitColorQuadView secondSplitQuad;
    s16 cutoutMaximumY;
    u32 splitVertex3Color;
    s32 rectangleIndex;
    u32 splitVertex2Color;
    GraphicsSplitColorQuadView firstSplitQuad;
    u32 splitVertex1Color;

    rectangleIndex = 0;
    goto c1;
b1:
    {
        s16 coverageMinimumX = cutoutRectangles[rectangleIndex].minimumX;
        GraphicsCutoutRectangleView *coverageRectangle = &cutoutRectangles[rectangleIndex];
        s16 coverageMaximumX = coverageRectangle->maximumX;
        if (coverageMinimumX <= inputQuad->vertex0X && inputQuad->vertex2X <= coverageMaximumX) {
            s16 coverageMinimumY = coverageRectangle->minimumY;
            s16 coverageMaximumY = coverageRectangle->maximumY;
            if (coverageMinimumY <= inputQuad->vertex0Y && inputQuad->vertex2Y <= coverageMaximumY) return outputCursor;
        }
    }
    rectangleIndex++;
c1:
    if (rectangleIndex < cutoutRectangleCount) goto b1;

    rectangleIndex = 0;
    goto c2;
b2:
    cutoutMinimumX = cutoutRectangles[rectangleIndex].minimumX;
    if (inputQuad->vertex2X <= cutoutMinimumX) goto next;
    cutoutMaximumX = cutoutRectangles[rectangleIndex].maximumX;
    if (inputQuad->vertex0X >= cutoutMaximumX) goto next;
    cutoutMinimumY = cutoutRectangles[rectangleIndex].minimumY;
    if (inputQuad->vertex2Y <= cutoutMinimumY) goto next;
    cutoutMaximumY = cutoutRectangles[rectangleIndex].maximumY;
    if (inputQuad->vertex0Y >= cutoutMaximumY) goto next;
    if (inputQuad->vertex0Y < cutoutMinimumY) {
    splitOffset = cutoutMinimumY - inputQuad->vertex0Y;
    interpolationSpan = inputQuad->vertex1Y - inputQuad->vertex0Y;
    splitVertex1Color = Color_InterpolateRgb555(inputQuad->vertex0ColorRgb555, inputQuad->vertex1ColorRgb555, interpolationSpan, splitOffset);
    splitVertex2Color = Color_InterpolateRgb555(inputQuad->vertex3ColorRgb555, inputQuad->vertex2ColorRgb555, interpolationSpan, splitOffset);
    firstSplitQuad.vertex0ColorRgb555 = inputQuad->vertex0ColorRgb555;
    firstSplitQuad.vertex1ColorRgb555 = splitVertex1Color;
    firstSplitQuad.vertex2ColorRgb555 = splitVertex2Color;
    firstSplitQuad.vertex3ColorRgb555 = inputQuad->vertex3ColorRgb555;
    firstSplitQuad.vertex0X = inputQuad->vertex0X;
    firstSplitQuad.vertex0Y = inputQuad->vertex0Y;
    firstSplitQuad.vertex1X = inputQuad->vertex1X;
    firstSplitQuad.vertex1Y = cutoutMinimumY;
    firstSplitQuad.vertex2X = inputQuad->vertex2X;
    firstSplitQuad.vertex2Y = cutoutMinimumY;
    firstSplitQuad.vertex3X = inputQuad->vertex3X;
    firstSplitQuad.vertex3Y = inputQuad->vertex3Y;
    secondSplitQuad.vertex0ColorRgb555 = splitVertex1Color;
    secondSplitQuad.vertex1ColorRgb555 = inputQuad->vertex1ColorRgb555;
    secondSplitQuad.vertex2ColorRgb555 = inputQuad->vertex2ColorRgb555;
    secondSplitQuad.vertex3ColorRgb555 = splitVertex2Color;
    secondSplitQuad.vertex0X = inputQuad->vertex0X;
    secondSplitQuad.vertex0Y = cutoutMinimumY;
    secondSplitQuad.vertex1X = inputQuad->vertex1X;
    secondSplitQuad.vertex1Y = inputQuad->vertex1Y;
    secondSplitQuad.vertex2X = inputQuad->vertex2X;
    secondSplitQuad.vertex2Y = inputQuad->vertex2Y;
    secondSplitQuad.vertex3X = inputQuad->vertex3X;
    secondSplitQuad.vertex3Y = cutoutMinimumY;
    outputCursor = Graphics_SubtractRectsFromColorQuad(&firstSplitQuad, cutoutRectangles, cutoutRectangleCount, outputCursor);
    return Graphics_SubtractRectsFromColorQuad(&secondSplitQuad, cutoutRectangles, cutoutRectangleCount, outputCursor);
    }
    if (inputQuad->vertex2Y > cutoutMaximumY) {
    splitOffset = cutoutMaximumY - inputQuad->vertex0Y;
    interpolationSpan = inputQuad->vertex1Y - inputQuad->vertex0Y;
    splitVertex1Color = Color_InterpolateRgb555(inputQuad->vertex0ColorRgb555, inputQuad->vertex1ColorRgb555, interpolationSpan, splitOffset);
    splitVertex2Color = Color_InterpolateRgb555(inputQuad->vertex3ColorRgb555, inputQuad->vertex2ColorRgb555, interpolationSpan, splitOffset);
    firstSplitQuad.vertex0ColorRgb555 = inputQuad->vertex0ColorRgb555;
    firstSplitQuad.vertex1ColorRgb555 = splitVertex1Color;
    firstSplitQuad.vertex2ColorRgb555 = splitVertex2Color;
    firstSplitQuad.vertex3ColorRgb555 = inputQuad->vertex3ColorRgb555;
    firstSplitQuad.vertex0X = inputQuad->vertex0X;
    firstSplitQuad.vertex0Y = inputQuad->vertex0Y;
    firstSplitQuad.vertex1X = inputQuad->vertex1X;
    firstSplitQuad.vertex1Y = cutoutMaximumY;
    firstSplitQuad.vertex2X = inputQuad->vertex2X;
    firstSplitQuad.vertex2Y = cutoutMaximumY;
    firstSplitQuad.vertex3X = inputQuad->vertex3X;
    firstSplitQuad.vertex3Y = inputQuad->vertex3Y;
    secondSplitQuad.vertex0ColorRgb555 = splitVertex1Color;
    secondSplitQuad.vertex1ColorRgb555 = inputQuad->vertex1ColorRgb555;
    secondSplitQuad.vertex2ColorRgb555 = inputQuad->vertex2ColorRgb555;
    secondSplitQuad.vertex3ColorRgb555 = splitVertex2Color;
    secondSplitQuad.vertex0X = inputQuad->vertex0X;
    secondSplitQuad.vertex0Y = cutoutMaximumY;
    secondSplitQuad.vertex1X = inputQuad->vertex1X;
    secondSplitQuad.vertex1Y = inputQuad->vertex1Y;
    secondSplitQuad.vertex2X = inputQuad->vertex2X;
    secondSplitQuad.vertex2Y = inputQuad->vertex2Y;
    secondSplitQuad.vertex3X = inputQuad->vertex3X;
    secondSplitQuad.vertex3Y = cutoutMaximumY;
    outputCursor = Graphics_SubtractRectsFromColorQuad(&firstSplitQuad, cutoutRectangles, cutoutRectangleCount, outputCursor);
    return Graphics_SubtractRectsFromColorQuad(&secondSplitQuad, cutoutRectangles, cutoutRectangleCount, outputCursor);
    }
    if (inputQuad->vertex0X < cutoutMinimumX) {
    splitOffset = cutoutMinimumX - inputQuad->vertex0X;
    interpolationSpan = inputQuad->vertex3X - inputQuad->vertex0X;
    splitVertex3Color = Color_InterpolateRgb555(inputQuad->vertex0ColorRgb555, inputQuad->vertex3ColorRgb555, interpolationSpan, splitOffset);
    splitVertex2Color = Color_InterpolateRgb555(inputQuad->vertex1ColorRgb555, inputQuad->vertex2ColorRgb555, interpolationSpan, splitOffset);
    firstSplitQuad.vertex0ColorRgb555 = inputQuad->vertex0ColorRgb555;
    firstSplitQuad.vertex1ColorRgb555 = inputQuad->vertex1ColorRgb555;
    firstSplitQuad.vertex2ColorRgb555 = splitVertex2Color;
    firstSplitQuad.vertex3ColorRgb555 = splitVertex3Color;
    firstSplitQuad.vertex0X = inputQuad->vertex0X;
    firstSplitQuad.vertex0Y = inputQuad->vertex0Y;
    firstSplitQuad.vertex1X = inputQuad->vertex1X;
    firstSplitQuad.vertex1Y = inputQuad->vertex1Y;
    firstSplitQuad.vertex2X = cutoutMinimumX;
    firstSplitQuad.vertex2Y = inputQuad->vertex2Y;
    firstSplitQuad.vertex3X = cutoutMinimumX;
    firstSplitQuad.vertex3Y = inputQuad->vertex3Y;
    secondSplitQuad.vertex0ColorRgb555 = splitVertex3Color;
    secondSplitQuad.vertex1ColorRgb555 = splitVertex2Color;
    secondSplitQuad.vertex2ColorRgb555 = inputQuad->vertex2ColorRgb555;
    secondSplitQuad.vertex3ColorRgb555 = inputQuad->vertex3ColorRgb555;
    secondSplitQuad.vertex0X = cutoutMinimumX;
    secondSplitQuad.vertex0Y = inputQuad->vertex0Y;
    secondSplitQuad.vertex1X = cutoutMinimumX;
    secondSplitQuad.vertex1Y = inputQuad->vertex1Y;
    secondSplitQuad.vertex2X = inputQuad->vertex2X;
    secondSplitQuad.vertex2Y = inputQuad->vertex2Y;
    secondSplitQuad.vertex3X = inputQuad->vertex3X;
    secondSplitQuad.vertex3Y = inputQuad->vertex3Y;
    outputCursor = Graphics_SubtractRectsFromColorQuad(&firstSplitQuad, cutoutRectangles, cutoutRectangleCount, outputCursor);
    return Graphics_SubtractRectsFromColorQuad(&secondSplitQuad, cutoutRectangles, cutoutRectangleCount, outputCursor);
    }
    if (inputQuad->vertex2X > cutoutMaximumX) {
    splitOffset = cutoutMaximumX - inputQuad->vertex0X;
    interpolationSpan = inputQuad->vertex3X - inputQuad->vertex0X;
    splitVertex3Color = Color_InterpolateRgb555(inputQuad->vertex0ColorRgb555, inputQuad->vertex3ColorRgb555, interpolationSpan, splitOffset);
    splitVertex2Color = Color_InterpolateRgb555(inputQuad->vertex1ColorRgb555, inputQuad->vertex2ColorRgb555, interpolationSpan, splitOffset);
    firstSplitQuad.vertex0ColorRgb555 = inputQuad->vertex0ColorRgb555;
    firstSplitQuad.vertex1ColorRgb555 = inputQuad->vertex1ColorRgb555;
    firstSplitQuad.vertex2ColorRgb555 = splitVertex2Color;
    firstSplitQuad.vertex3ColorRgb555 = splitVertex3Color;
    firstSplitQuad.vertex0X = inputQuad->vertex0X;
    firstSplitQuad.vertex0Y = inputQuad->vertex0Y;
    firstSplitQuad.vertex1X = inputQuad->vertex1X;
    firstSplitQuad.vertex1Y = inputQuad->vertex1Y;
    firstSplitQuad.vertex2X = cutoutMaximumX;
    firstSplitQuad.vertex2Y = inputQuad->vertex2Y;
    firstSplitQuad.vertex3X = cutoutMaximumX;
    firstSplitQuad.vertex3Y = inputQuad->vertex3Y;
    secondSplitQuad.vertex0ColorRgb555 = splitVertex3Color;
    secondSplitQuad.vertex1ColorRgb555 = splitVertex2Color;
    secondSplitQuad.vertex2ColorRgb555 = inputQuad->vertex2ColorRgb555;
    secondSplitQuad.vertex3ColorRgb555 = inputQuad->vertex3ColorRgb555;
    secondSplitQuad.vertex0X = cutoutMaximumX;
    secondSplitQuad.vertex0Y = inputQuad->vertex0Y;
    secondSplitQuad.vertex1X = cutoutMaximumX;
    secondSplitQuad.vertex1Y = inputQuad->vertex1Y;
    secondSplitQuad.vertex2X = inputQuad->vertex2X;
    secondSplitQuad.vertex2Y = inputQuad->vertex2Y;
    secondSplitQuad.vertex3X = inputQuad->vertex3X;
    secondSplitQuad.vertex3Y = inputQuad->vertex3Y;
    outputCursor = Graphics_SubtractRectsFromColorQuad(&firstSplitQuad, cutoutRectangles, cutoutRectangleCount, outputCursor);
    return Graphics_SubtractRectsFromColorQuad(&secondSplitQuad, cutoutRectangles, cutoutRectangleCount, outputCursor);
    }
next:
    rectangleIndex++;
c2:
    if (rectangleIndex < cutoutRectangleCount) goto b2;
    MI_CpuCopy8(inputQuad, outputCursor, 0x38);
    return outputCursor + 1;
}
