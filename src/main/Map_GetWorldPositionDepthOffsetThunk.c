#include "types.h"
extern s32 Map_GetWorldPositionDepthOffset();
s32 Map_GetWorldPositionDepthOffsetThunk()
{
    return Map_GetWorldPositionDepthOffset();
}
