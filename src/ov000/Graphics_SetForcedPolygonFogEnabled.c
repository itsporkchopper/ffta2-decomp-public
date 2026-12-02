#include "graphics_command_storage.h"

void Graphics_SetForcedPolygonFogEnabled(u32 forcedPolygonFogEnabled)
{
    gGraphicsForcedPolygonFogOverride.forcedPolygonFogOverride = forcedPolygonFogEnabled;
}
