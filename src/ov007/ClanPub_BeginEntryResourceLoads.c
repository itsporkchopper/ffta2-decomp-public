#include "entry_data.h"

extern void ResourceLoad_BeginEntryDataPairLoads(u32 entryPairIndex, u32 n);

u32 ClanPub_BeginEntryResourceLoads(u32 entryId)
{
    EntryResourceRecord *entryResource;
    if (entryId >= 0x200) {
        return 0;
    }
    entryResource = SystemData_GetEntryResourceRecord(entryId);
    if (entryResource->resourceId == 0) {
        return 0;
    }
    ResourceLoad_BeginEntryDataPairLoads(entryResource->resourceId, 7);
    return 1;
}
