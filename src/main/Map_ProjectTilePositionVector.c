#include "map_projection.h"

void Map_ProjectTilePositionVector(s16 projectedPosition[3], u8 tilePosition[3])
{
    s16 worldPosition[3];
    Map_TileToWorldPositionVector(worldPosition, tilePosition);
    Map_ProjectWorldPositionVector(projectedPosition, worldPosition);
}
