#ifndef FFTA2_GRAPHICS_QUAD_TRANSFORM_H
#define FFTA2_GRAPHICS_QUAD_TRANSFORM_H

#include "assert_size.h"
#include "types.h"

typedef struct { s32 x, y, z; } GraphicsPositionVector;
SYSTEM_DATA_ASSERT_SIZE(GraphicsPositionVector, 0xc);

void MTX_Copy33To44_(const s32 *transformMatrix, void *destinationMatrix);

#endif
