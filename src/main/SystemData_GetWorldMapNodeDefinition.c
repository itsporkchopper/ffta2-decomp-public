#include "world_map_data.h"

WorldMapNodeDefinition *SystemData_GetWorldMapNodeDefinition(s32 idx)
{
    WorldMapNodeDefinition *t = SystemData_GetTable(SYSTEM_DATA_WORLD_MAP_NODE);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 137) {
        idx = 137;
    }
    return &t[idx];
}
