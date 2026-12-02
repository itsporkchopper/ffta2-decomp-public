#include "types.h"

typedef struct { s16 minimumX, minimumY, maximumX, maximumY; } GraphicsCutoutRectangleView;
typedef struct { s16 vertex0X, vertex1X, vertex2X, vertex3X, vertex0Y, vertex1Y, vertex2Y, vertex3Y; s32 vertex0TexCoordA, vertex1TexCoordA, vertex2TexCoordA, vertex3TexCoordA, vertex0TexCoordB, vertex1TexCoordB, vertex2TexCoordB, vertex3TexCoordB; } GraphicsSplitTexturedQuadView;

extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern GraphicsSplitTexturedQuadView *Graphics_SubtractRectsFromTexturedQuad(GraphicsSplitTexturedQuadView *sourceQuad, GraphicsCutoutRectangleView *rects, s32 n, GraphicsSplitTexturedQuadView *out);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_propagation off
GraphicsSplitTexturedQuadView *Graphics_SubtractRectsFromTexturedQuad(GraphicsSplitTexturedQuadView *sourceQuad, GraphicsCutoutRectangleView *rects, s32 n, GraphicsSplitTexturedQuadView *outputQuads)
{
    s32 rectangleIndex;
    GraphicsSplitTexturedQuadView secondSplitQuad;
    s16 cutoutMinimumX;
    s32 an;
    s32 bn;
    enum { a2n_MIN = (-2147483647 - 1), a2n_MAX = 2147483647 } a2n;
    s16 cutoutMinimumY;
    GraphicsSplitTexturedQuadView firstSplitQuad;
    s16 cutoutMaximumX;
    s32 interpolationSpan;
    s32 b2n;
    s16 cutoutMaximumY;
    s32 splitOffset;

    rectangleIndex = 0;
    goto c1;
b1:
    {
        s16 coverageMinimumX = rects[rectangleIndex].minimumX;
        GraphicsCutoutRectangleView *coverageRectangle = &rects[rectangleIndex];
        s16 coverageMaximumX = coverageRectangle->maximumX;
        if (coverageMinimumX <= sourceQuad->vertex0X && sourceQuad->vertex2X <= coverageMaximumX) {
            s16 coverageMinimumY = coverageRectangle->minimumY;
            s16 coverageMaximumY = coverageRectangle->maximumY;
            if (coverageMinimumY <= sourceQuad->vertex0Y && sourceQuad->vertex2Y <= coverageMaximumY) return outputQuads;
        }
    }
    rectangleIndex++;
c1:
    if (rectangleIndex < n) goto b1;

    rectangleIndex = 0;
    goto c2;
b2:
    cutoutMinimumX = rects[rectangleIndex].minimumX;
    if (sourceQuad->vertex2X <= cutoutMinimumX) goto next;
    cutoutMaximumX = rects[rectangleIndex].maximumX;
    if (sourceQuad->vertex0X >= cutoutMaximumX) goto next;
    cutoutMinimumY = rects[rectangleIndex].minimumY;
    if (sourceQuad->vertex2Y <= cutoutMinimumY) goto next;
    cutoutMaximumY = rects[rectangleIndex].maximumY;
    if (sourceQuad->vertex0Y >= cutoutMaximumY) goto next;
    if (sourceQuad->vertex0Y < cutoutMinimumY) {
    splitOffset = cutoutMinimumY - sourceQuad->vertex0Y;
    interpolationSpan = sourceQuad->vertex1Y - sourceQuad->vertex0Y;
    bn = sourceQuad->vertex0TexCoordB + splitOffset * (sourceQuad->vertex1TexCoordB - sourceQuad->vertex0TexCoordB) / interpolationSpan;
    b2n = sourceQuad->vertex3TexCoordB + splitOffset * (sourceQuad->vertex2TexCoordB - sourceQuad->vertex3TexCoordB) / interpolationSpan;
    an = sourceQuad->vertex0TexCoordA + splitOffset * (sourceQuad->vertex1TexCoordA - sourceQuad->vertex0TexCoordA) / interpolationSpan;
    a2n = sourceQuad->vertex3TexCoordA + splitOffset * (sourceQuad->vertex2TexCoordA - sourceQuad->vertex3TexCoordA) / interpolationSpan;
    firstSplitQuad.vertex0TexCoordA = sourceQuad->vertex0TexCoordA;
    firstSplitQuad.vertex0TexCoordB = sourceQuad->vertex0TexCoordB;
    firstSplitQuad.vertex1TexCoordA = an;
    firstSplitQuad.vertex1TexCoordB = bn;
    firstSplitQuad.vertex2TexCoordA = a2n;
    firstSplitQuad.vertex2TexCoordB = b2n;
    firstSplitQuad.vertex3TexCoordA = sourceQuad->vertex3TexCoordA;
    firstSplitQuad.vertex3TexCoordB = sourceQuad->vertex3TexCoordB;
    firstSplitQuad.vertex0X = sourceQuad->vertex0X;
    firstSplitQuad.vertex0Y = sourceQuad->vertex0Y;
    firstSplitQuad.vertex1X = sourceQuad->vertex1X;
    firstSplitQuad.vertex1Y = cutoutMinimumY;
    firstSplitQuad.vertex2X = sourceQuad->vertex2X;
    firstSplitQuad.vertex2Y = cutoutMinimumY;
    firstSplitQuad.vertex3X = sourceQuad->vertex3X;
    firstSplitQuad.vertex3Y = sourceQuad->vertex3Y;
    secondSplitQuad.vertex0TexCoordA = an;
    secondSplitQuad.vertex0TexCoordB = bn;
    secondSplitQuad.vertex1TexCoordA = sourceQuad->vertex1TexCoordA;
    secondSplitQuad.vertex1TexCoordB = sourceQuad->vertex1TexCoordB;
    secondSplitQuad.vertex2TexCoordA = sourceQuad->vertex2TexCoordA;
    secondSplitQuad.vertex2TexCoordB = sourceQuad->vertex2TexCoordB;
    secondSplitQuad.vertex3TexCoordA = a2n;
    secondSplitQuad.vertex3TexCoordB = b2n;
    secondSplitQuad.vertex0X = sourceQuad->vertex0X;
    secondSplitQuad.vertex0Y = cutoutMinimumY;
    secondSplitQuad.vertex1X = sourceQuad->vertex1X;
    secondSplitQuad.vertex1Y = sourceQuad->vertex1Y;
    secondSplitQuad.vertex2X = sourceQuad->vertex2X;
    secondSplitQuad.vertex2Y = sourceQuad->vertex2Y;
    secondSplitQuad.vertex3X = sourceQuad->vertex3X;
    secondSplitQuad.vertex3Y = cutoutMinimumY;
    outputQuads = Graphics_SubtractRectsFromTexturedQuad(&firstSplitQuad, rects, n, outputQuads);
    return Graphics_SubtractRectsFromTexturedQuad(&secondSplitQuad, rects, n, outputQuads);
    }
    if (sourceQuad->vertex2Y > cutoutMaximumY) {
    splitOffset = cutoutMaximumY - sourceQuad->vertex0Y;
    interpolationSpan = sourceQuad->vertex1Y - sourceQuad->vertex0Y;
    bn = sourceQuad->vertex0TexCoordB + splitOffset * (sourceQuad->vertex1TexCoordB - sourceQuad->vertex0TexCoordB) / interpolationSpan;
    b2n = sourceQuad->vertex3TexCoordB + splitOffset * (sourceQuad->vertex2TexCoordB - sourceQuad->vertex3TexCoordB) / interpolationSpan;
    an = sourceQuad->vertex0TexCoordA + splitOffset * (sourceQuad->vertex1TexCoordA - sourceQuad->vertex0TexCoordA) / interpolationSpan;
    a2n = sourceQuad->vertex3TexCoordA + splitOffset * (sourceQuad->vertex2TexCoordA - sourceQuad->vertex3TexCoordA) / interpolationSpan;
    firstSplitQuad.vertex0TexCoordA = sourceQuad->vertex0TexCoordA;
    firstSplitQuad.vertex0TexCoordB = sourceQuad->vertex0TexCoordB;
    firstSplitQuad.vertex1TexCoordA = an;
    firstSplitQuad.vertex1TexCoordB = bn;
    firstSplitQuad.vertex2TexCoordA = a2n;
    firstSplitQuad.vertex2TexCoordB = b2n;
    firstSplitQuad.vertex3TexCoordA = sourceQuad->vertex3TexCoordA;
    firstSplitQuad.vertex3TexCoordB = sourceQuad->vertex3TexCoordB;
    firstSplitQuad.vertex0X = sourceQuad->vertex0X;
    firstSplitQuad.vertex0Y = sourceQuad->vertex0Y;
    firstSplitQuad.vertex1X = sourceQuad->vertex1X;
    firstSplitQuad.vertex1Y = cutoutMaximumY;
    firstSplitQuad.vertex2X = sourceQuad->vertex2X;
    firstSplitQuad.vertex2Y = cutoutMaximumY;
    firstSplitQuad.vertex3X = sourceQuad->vertex3X;
    firstSplitQuad.vertex3Y = sourceQuad->vertex3Y;
    secondSplitQuad.vertex0TexCoordA = an;
    secondSplitQuad.vertex0TexCoordB = bn;
    secondSplitQuad.vertex1TexCoordA = sourceQuad->vertex1TexCoordA;
    secondSplitQuad.vertex1TexCoordB = sourceQuad->vertex1TexCoordB;
    secondSplitQuad.vertex2TexCoordA = sourceQuad->vertex2TexCoordA;
    secondSplitQuad.vertex2TexCoordB = sourceQuad->vertex2TexCoordB;
    secondSplitQuad.vertex3TexCoordA = a2n;
    secondSplitQuad.vertex3TexCoordB = b2n;
    secondSplitQuad.vertex0X = sourceQuad->vertex0X;
    secondSplitQuad.vertex0Y = cutoutMaximumY;
    secondSplitQuad.vertex1X = sourceQuad->vertex1X;
    secondSplitQuad.vertex1Y = sourceQuad->vertex1Y;
    secondSplitQuad.vertex2X = sourceQuad->vertex2X;
    secondSplitQuad.vertex2Y = sourceQuad->vertex2Y;
    secondSplitQuad.vertex3X = sourceQuad->vertex3X;
    secondSplitQuad.vertex3Y = cutoutMaximumY;
    outputQuads = Graphics_SubtractRectsFromTexturedQuad(&firstSplitQuad, rects, n, outputQuads);
    return Graphics_SubtractRectsFromTexturedQuad(&secondSplitQuad, rects, n, outputQuads);
    }
    if (sourceQuad->vertex0X < cutoutMinimumX) {
    splitOffset = cutoutMinimumX - sourceQuad->vertex0X;
    interpolationSpan = sourceQuad->vertex3X - sourceQuad->vertex0X;
    an = sourceQuad->vertex0TexCoordA + splitOffset * (sourceQuad->vertex3TexCoordA - sourceQuad->vertex0TexCoordA) / interpolationSpan;
    a2n = sourceQuad->vertex1TexCoordA + splitOffset * (sourceQuad->vertex2TexCoordA - sourceQuad->vertex1TexCoordA) / interpolationSpan;
    bn = sourceQuad->vertex0TexCoordB + splitOffset * (sourceQuad->vertex3TexCoordB - sourceQuad->vertex0TexCoordB) / interpolationSpan;
    b2n = sourceQuad->vertex1TexCoordB + splitOffset * (sourceQuad->vertex2TexCoordB - sourceQuad->vertex1TexCoordB) / interpolationSpan;
    firstSplitQuad.vertex0TexCoordA = sourceQuad->vertex0TexCoordA;
    firstSplitQuad.vertex0TexCoordB = sourceQuad->vertex0TexCoordB;
    firstSplitQuad.vertex1TexCoordA = sourceQuad->vertex1TexCoordA;
    firstSplitQuad.vertex1TexCoordB = sourceQuad->vertex1TexCoordB;
    firstSplitQuad.vertex2TexCoordA = a2n;
    firstSplitQuad.vertex2TexCoordB = b2n;
    firstSplitQuad.vertex3TexCoordA = an;
    firstSplitQuad.vertex3TexCoordB = bn;
    firstSplitQuad.vertex0X = sourceQuad->vertex0X;
    firstSplitQuad.vertex0Y = sourceQuad->vertex0Y;
    firstSplitQuad.vertex1X = sourceQuad->vertex1X;
    firstSplitQuad.vertex1Y = sourceQuad->vertex1Y;
    firstSplitQuad.vertex2X = cutoutMinimumX;
    firstSplitQuad.vertex2Y = sourceQuad->vertex2Y;
    firstSplitQuad.vertex3X = cutoutMinimumX;
    firstSplitQuad.vertex3Y = sourceQuad->vertex3Y;
    secondSplitQuad.vertex0TexCoordA = an;
    secondSplitQuad.vertex0TexCoordB = bn;
    secondSplitQuad.vertex1TexCoordA = a2n;
    secondSplitQuad.vertex1TexCoordB = b2n;
    secondSplitQuad.vertex2TexCoordA = sourceQuad->vertex2TexCoordA;
    secondSplitQuad.vertex2TexCoordB = sourceQuad->vertex2TexCoordB;
    secondSplitQuad.vertex3TexCoordA = sourceQuad->vertex3TexCoordA;
    secondSplitQuad.vertex3TexCoordB = sourceQuad->vertex3TexCoordB;
    secondSplitQuad.vertex0X = cutoutMinimumX;
    secondSplitQuad.vertex0Y = sourceQuad->vertex0Y;
    secondSplitQuad.vertex1X = cutoutMinimumX;
    secondSplitQuad.vertex1Y = sourceQuad->vertex1Y;
    secondSplitQuad.vertex2X = sourceQuad->vertex2X;
    secondSplitQuad.vertex2Y = sourceQuad->vertex2Y;
    a2n = sourceQuad->vertex3X;
    secondSplitQuad.vertex3X = a2n;
    a2n = sourceQuad->vertex3Y;
    secondSplitQuad.vertex3Y = a2n;
    outputQuads = Graphics_SubtractRectsFromTexturedQuad(&firstSplitQuad, rects, n, outputQuads);
    return Graphics_SubtractRectsFromTexturedQuad(&secondSplitQuad, rects, n, outputQuads);
    }
    if (sourceQuad->vertex2X > cutoutMaximumX) {
    splitOffset = cutoutMaximumX - sourceQuad->vertex0X;
    interpolationSpan = sourceQuad->vertex3X - sourceQuad->vertex0X;
    an = sourceQuad->vertex0TexCoordA + splitOffset * (sourceQuad->vertex3TexCoordA - sourceQuad->vertex0TexCoordA) / interpolationSpan;
    a2n = sourceQuad->vertex1TexCoordA + splitOffset * (sourceQuad->vertex2TexCoordA - sourceQuad->vertex1TexCoordA) / interpolationSpan;
    bn = sourceQuad->vertex0TexCoordB + splitOffset * (sourceQuad->vertex3TexCoordB - sourceQuad->vertex0TexCoordB) / interpolationSpan;
    b2n = sourceQuad->vertex1TexCoordB + splitOffset * (sourceQuad->vertex2TexCoordB - sourceQuad->vertex1TexCoordB) / interpolationSpan;
    firstSplitQuad.vertex0TexCoordA = sourceQuad->vertex0TexCoordA;
    firstSplitQuad.vertex0TexCoordB = sourceQuad->vertex0TexCoordB;
    firstSplitQuad.vertex1TexCoordA = sourceQuad->vertex1TexCoordA;
    firstSplitQuad.vertex1TexCoordB = sourceQuad->vertex1TexCoordB;
    firstSplitQuad.vertex2TexCoordA = a2n;
    firstSplitQuad.vertex2TexCoordB = b2n;
    firstSplitQuad.vertex3TexCoordA = an;
    firstSplitQuad.vertex3TexCoordB = bn;
    firstSplitQuad.vertex0X = sourceQuad->vertex0X;
    firstSplitQuad.vertex0Y = sourceQuad->vertex0Y;
    firstSplitQuad.vertex1X = sourceQuad->vertex1X;
    firstSplitQuad.vertex1Y = sourceQuad->vertex1Y;
    firstSplitQuad.vertex2X = cutoutMaximumX;
    firstSplitQuad.vertex2Y = sourceQuad->vertex2Y;
    firstSplitQuad.vertex3X = cutoutMaximumX;
    firstSplitQuad.vertex3Y = sourceQuad->vertex3Y;
    secondSplitQuad.vertex0TexCoordA = an;
    secondSplitQuad.vertex0TexCoordB = bn;
    secondSplitQuad.vertex1TexCoordA = a2n;
    secondSplitQuad.vertex1TexCoordB = b2n;
    secondSplitQuad.vertex2TexCoordA = sourceQuad->vertex2TexCoordA;
    secondSplitQuad.vertex2TexCoordB = sourceQuad->vertex2TexCoordB;
    secondSplitQuad.vertex3TexCoordA = sourceQuad->vertex3TexCoordA;
    secondSplitQuad.vertex3TexCoordB = sourceQuad->vertex3TexCoordB;
    secondSplitQuad.vertex0X = cutoutMaximumX;
    secondSplitQuad.vertex0Y = sourceQuad->vertex0Y;
    secondSplitQuad.vertex1X = cutoutMaximumX;
    secondSplitQuad.vertex1Y = sourceQuad->vertex1Y;
    secondSplitQuad.vertex2X = sourceQuad->vertex2X;
    secondSplitQuad.vertex2Y = sourceQuad->vertex2Y;
    a2n = sourceQuad->vertex3X;
    secondSplitQuad.vertex3X = a2n;
    a2n = sourceQuad->vertex3Y;
    secondSplitQuad.vertex3Y = a2n;
    outputQuads = Graphics_SubtractRectsFromTexturedQuad(&firstSplitQuad, rects, n, outputQuads);
    return Graphics_SubtractRectsFromTexturedQuad(&secondSplitQuad, rects, n, outputQuads);
    }
next:
    rectangleIndex++;
c2:
    if (rectangleIndex < n) goto b2;
    MI_CpuCopy8(sourceQuad, outputQuads, 0x30);
    return outputQuads + 1;
}
