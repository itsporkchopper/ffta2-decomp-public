#include "entry_data.h"
#include "world_map_data.h"

u8 MenuWidget_FindEntryMessageOffset(u32 entryId)
{
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    s32 i;
    if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0 || SystemData_GetTable(SYSTEM_DATA_WORLD_MAP_AREA_NODE_RANGE) == 0) {
        return 0;
    }
    i = 1;
    goto cond;
body:
    {
        WorldMapAreaNodeRange *areaNodeRange = SystemData_GetWorldMapAreaNodeRange(i);
        u8 locationNodeId = entryDefinition->locationNodeId;
        if (locationNodeId >= areaNodeRange->firstNodeId && locationNodeId <= areaNodeRange->lastNodeId) {
            return i;
        }
    }
    i++;
cond:
    if (i < 0x15) goto body;
    return 0;
}
