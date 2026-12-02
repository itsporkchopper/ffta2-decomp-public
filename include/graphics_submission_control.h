#ifndef FFTA2_GRAPHICS_SUBMISSION_CONTROL_H
#define FFTA2_GRAPHICS_SUBMISSION_CONTROL_H

#include "types.h"

typedef struct {
    u8 polygonId;
    u8 reserved[3];
    u32 vertexColoredTexturedQuadEnabled;
} GraphicsSubmissionControl;

typedef char GraphicsSubmissionControlSizeCheck[(sizeof(GraphicsSubmissionControl) == 8) ? 1 : -1];

extern GraphicsSubmissionControl gGraphicsPolygonIdCounter;
extern u32 gGraphicsVertexColoredTexturedQuadSubmissionGate;

#endif
