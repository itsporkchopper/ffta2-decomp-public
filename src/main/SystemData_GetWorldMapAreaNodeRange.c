#include "world_map_data.h"

WorldMapAreaNodeRange *SystemData_GetWorldMapAreaNodeRange(s32 idx)
{
    WorldMapAreaNodeRange *t = SystemData_GetTable(SYSTEM_DATA_WORLD_MAP_AREA_NODE_RANGE);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 20) {
        idx = 20;
    }
    return &t[idx];
}
