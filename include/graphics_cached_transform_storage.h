#ifndef GRAPHICS_CACHED_TRANSFORM_STORAGE_H
#define GRAPHICS_CACHED_TRANSFORM_STORAGE_H

#include "types.h"

typedef struct {
    u32 elements[16];
} EfxMeshMatrix4x4;

extern EfxMeshMatrix4x4 gGraphicsCachedCombinedTransformMatrix;

#endif
