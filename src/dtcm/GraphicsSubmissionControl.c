#include "graphics_submission_control.h"

// linker-alias: gGraphicsPolygonIdCounterUnreferencedStorage gGraphicsPolygonIdCounter 1 .data
// linker-alias: gGraphicsVertexColoredTexturedQuadSubmissionGate gGraphicsPolygonIdCounter 4 .data
GraphicsSubmissionControl gGraphicsPolygonIdCounter = {
    0x20,
    { 0, 0, 0 },
    1,
};
