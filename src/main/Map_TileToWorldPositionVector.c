#include "map_projection.h"

void Map_TileToWorldPositionVector(s16 worldPosition[3], u8 tilePosition[3])
{
    worldPosition[0] = tilePosition[0] * 32 + 16;
    worldPosition[1] = tilePosition[1] * 16;
    worldPosition[2] = tilePosition[2] * 32 + 16;
}
