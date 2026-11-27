#include "types.h"
extern u32 gGraphicsForcedPolygonFogOverride;
void Graphics_SetForcedPolygonFogEnabled(u32 v)
{
    gGraphicsForcedPolygonFogOverride = v;
}
