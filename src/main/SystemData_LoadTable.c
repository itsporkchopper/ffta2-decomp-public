#include "types.h"
typedef struct { u32 v; u32 pad; } P;
typedef struct { u8 p[0x10]; u32 f10; } R;
extern P gSystemDataTables[];
extern P gSystemDataPendingRequests[];
extern u32 gSystemDataArchiveIndex;
extern u8 gSystemDataPakPath[];
extern R *FileEntry_LoadPackedAllocatedByMode(u32 a, u8 *b, u32 c, s32 d, s32 e, s32 f);
void SystemData_LoadTable(u32 idx, s32 a)
{
    u32 n = idx;
    s32 t;
    u32 g;
    if (n > 0x2d) n = 0x2d;
    if (gSystemDataTables[n].v != 0 || gSystemDataPendingRequests[n].v != 0) return;
    t = a;
    g = gSystemDataArchiveIndex;
    if (t == -1) {
        switch (n) {
        case 8: case 9: case 10: case 11:
        case 12: case 13: case 14: case 15:
            t = 6;
            break;
        default:
            t = 7;
            break;
        }
    }
    {
        R *r = FileEntry_LoadPackedAllocatedByMode(g, gSystemDataPakPath, n, t, 1, 1);
        gSystemDataTables[n].v = r->f10;
        gSystemDataPendingRequests[n].v = (u32)r;
    }
}
