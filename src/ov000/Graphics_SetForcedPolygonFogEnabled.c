#include "types.h"
extern u32 gGraphicsForcedPolygonFogOverride;
void Graphics_SetForcedPolygonFogEnabled(u32 forcedPolygonFogEnabled)
{
    gGraphicsForcedPolygonFogOverride = forcedPolygonFogEnabled;
}
