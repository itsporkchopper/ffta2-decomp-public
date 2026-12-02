#include "map_projection.h"
void Map_ProjectWorldPositionVector(s16 projectedPosition[3], s16 worldPosition[3])
{
    projectedPosition[0] = (worldPosition[0] - worldPosition[2]) >> 1;
    projectedPosition[0] += 0x200;
    projectedPosition[1] = ((worldPosition[0] + worldPosition[2]) >> 2) - (worldPosition[1] >> 1);
    projectedPosition[1] += 0x100;
    projectedPosition[2] = worldPosition[0] + worldPosition[2];
    projectedPosition[2] += 0x80;
}
