#ifndef GRAPHICS_OVERLAY_VIEW_TABLES_H
#define GRAPHICS_OVERLAY_VIEW_TABLES_H

#include "types.h"

typedef struct { s32 x, y, z; } GraphicsViewVector;
typedef struct { u32 values[4]; } GraphicsQuadDepthOffsetTable;
extern const GraphicsViewVector gGraphicsQuadViewEyePosition[4];
extern const GraphicsViewVector gGraphicsQuadViewUpVector;
extern const GraphicsViewVector gGraphicsDepthScaledViewEyePosition;
extern const GraphicsViewVector gGraphicsDepthScaledViewUpVector;
extern const GraphicsQuadDepthOffsetTable gGraphicsOrthographicQuadDepthOffsets[2];
extern const GraphicsQuadDepthOffsetTable gGraphicsClippedQuadDepthOffsets;
extern const GraphicsViewVector gGraphicsMapRelativeViewEyeTemplate[4];
extern const GraphicsViewVector gGraphicsMapRelativeViewUpTemplate;
extern const GraphicsViewVector gGraphicsProjectionOffsetViewEyeTemplate;
extern const GraphicsViewVector gGraphicsProjectionOffsetViewUpTemplate;

#endif
