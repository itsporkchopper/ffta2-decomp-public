#include "types.h"
typedef struct { u32 v; u32 pad; } P;
extern P gSystemDataTables[];
extern P gSystemDataPendingRequests[];
u32 SystemData_GetTable(u32 idx)
{
    u32 n = idx;
    if (n > 0x2d) n = 0x2d;
    if (gSystemDataPendingRequests[n].v != 0) return 0;
    return gSystemDataTables[n].v;
}
