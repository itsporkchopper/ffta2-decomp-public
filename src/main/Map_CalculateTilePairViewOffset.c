#include "map_projection.h"
typedef struct { s16 x, y, z; } V;
void Map_CalculateTilePairViewOffset(s16 *out, s32 sourceTileX, s32 sourceTileY, s32 destinationTileX, u8 destinationTileY)
{
    V sourceProjected;
    V destinationProjected;
    s32 midpointX, midpointY, destinationScreenX, destinationScreenY; s16 viewOffsetX, viewOffsetY;
    Map_ProjectTileSurfacePositionUnadjustedDepth(&sourceProjected.x, &sourceProjected.y, &sourceProjected.z, sourceTileX, sourceTileY);
    Map_ProjectTileSurfacePositionUnadjustedDepth(&destinationProjected.x, &destinationProjected.y, &destinationProjected.z, destinationTileX, destinationTileY);
    midpointX = (s16)(sourceProjected.x + ((destinationProjected.x - sourceProjected.x) >> 1)); midpointY = (s16)(sourceProjected.y + ((destinationProjected.y - sourceProjected.y) >> 1)); destinationScreenX = destinationProjected.x - (s16)(midpointX - 0x80); destinationScreenY = destinationProjected.y - (s16)(midpointY - 0x78); viewOffsetX = midpointX - 0x80; viewOffsetY = midpointY - 0x78;
    if (destinationScreenX < 0x20) viewOffsetX = viewOffsetX - (0x20 - destinationScreenX);
    if (destinationScreenY < 0x30) viewOffsetY = viewOffsetY - (0x30 - destinationScreenY);
    if (destinationScreenX > 0xe0) viewOffsetX = viewOffsetX - (0xe0 - destinationScreenX);
    if (destinationScreenY > 0xa0) viewOffsetY = viewOffsetY - (0xa0 - destinationScreenY);
    out[0] = viewOffsetX;
    out[1] = viewOffsetY;
    out[2] = 0;
}
