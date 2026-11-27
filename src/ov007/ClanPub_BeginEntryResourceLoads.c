#include "types.h"

extern u16 *SystemData_GetEntryResourceRecord(u32 id);
extern void ResourceLoad_BeginEntryDataPairLoads(u32 v, u32 n);

u32 ClanPub_BeginEntryResourceLoads(u32 id)
{
    u16 *p;
    if (id >= 0x200) {
        return 0;
    }
    p = SystemData_GetEntryResourceRecord(id);
    if (*p == 0) {
        return 0;
    }
    ResourceLoad_BeginEntryDataPairLoads(*p, 7);
    return 1;
}
