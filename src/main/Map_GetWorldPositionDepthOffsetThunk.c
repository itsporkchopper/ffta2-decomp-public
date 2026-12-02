#include "map_projection.h"
s32 Map_GetWorldPositionDepthOffsetThunk(s16 worldPosition[3])
{
    return Map_GetWorldPositionDepthOffset(worldPosition);
}
