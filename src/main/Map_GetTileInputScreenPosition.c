#include "map_projection.h"
extern void Map_GetViewPosition(s16 *, s16 *);
void Map_GetTileInputScreenPosition(u32 tileX, u32 tileY, s16 *screenXOut, s16 *screenYOut)
{
    s16 projectedScreenX, projectedScreenY, projectedDepth, viewX, viewY;
    Map_ProjectTileSurfacePosition(&projectedScreenX, &projectedScreenY, &projectedDepth, (u8)tileX, (u8)tileY);
    Map_GetViewPosition(&viewX, &viewY);
    projectedScreenX = projectedScreenX - viewX;
    projectedScreenY = projectedScreenY - (viewY + 0x18);
    if (screenXOut != 0) *screenXOut = projectedScreenX;
    if (screenYOut != 0) *screenYOut = projectedScreenY;
}
