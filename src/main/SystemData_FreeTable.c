#include "types.h"
typedef struct { u32 v; u32 pad; } P;
extern P gSystemDataTables[];
extern void Mem_Free(u32 p);
void SystemData_FreeTable(u32 idx)
{
    u32 n = idx;
    if (n > 0x2d) n = 0x2d;
    if (gSystemDataTables[n].v == 0) return;
    Mem_Free(gSystemDataTables[n].v);
    gSystemDataTables[n].v = 0;
}
