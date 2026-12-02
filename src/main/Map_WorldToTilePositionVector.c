#include "map_projection.h"

void Map_WorldToTilePositionVector(u8 tilePosition[3], s16 worldPosition[3])
{
    tilePosition[0] = worldPosition[0] / 32;
    tilePosition[1] = worldPosition[1] / 16;
    tilePosition[2] = worldPosition[2] / 32;
}
