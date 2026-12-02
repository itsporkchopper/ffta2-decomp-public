#include "system_data.h"

/* One word of a table slot; the slots interleave the loaded table
 * (gSystemDataTables) and its pending read (gSystemDataPendingRequests). */
typedef struct {
    u32 value;
    u32 otherValue;
} SystemDataSlotWord;

typedef struct {
    u8 pad[0x10];
    u32 loadedData;
} SystemDataPackedLoad;

u32 gSystemDataArchiveIndex;
extern SystemDataSlotWord gSystemDataTables[SYSTEM_DATA_TABLE_COUNT];
extern SystemDataSlotWord gSystemDataPendingRequests[];
extern u8 gSystemDataPakPath[];
extern u8 gSystemDataRomIndexPath[];

extern SystemDataPackedLoad *FileEntry_LoadPackedAllocatedByMode(u32 packedIndexAddress, u8 *archivePathAddress, u32 entryIndex, s32 heapId, s32 mode, s32 queuePartition);
extern s32 FileEntry_IsDone(u32 entry);
extern void FileEntry_Close(u32 slot);
extern void Mem_Free(u32 ptr);
extern u32 UiResource_LoadFileByMode(u8 *path, s32 heapId, s32 mode);

void SystemData_LoadTable(u32 idx, s32 a)
{
    u32 n = idx;
    s32 t;
    u32 g;
    if (n > 0x2d) n = 0x2d;
    if (gSystemDataTables[n].value != 0 || gSystemDataPendingRequests[n].value != 0) return;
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
        SystemDataPackedLoad *r = FileEntry_LoadPackedAllocatedByMode(g, gSystemDataPakPath, n, t, 1, 1);
        gSystemDataTables[n].value = r->loadedData;
        gSystemDataPendingRequests[n].value = (u32)r;
    }
}

BOOL SystemData_PollLoads(void)
{
    u32 p;
    s32 z = 0;
    s32 i = 0;
    goto cond;
body:
    p = gSystemDataPendingRequests[i].value;
    if (p != 0) {
        if (FileEntry_IsDone(p) != 0) {
            FileEntry_Close(p);
            gSystemDataPendingRequests[i].value = z;
        } else {
            return 0;
        }
    }
    i++;
cond:
    if (i < 0x2e) goto body;
    return 1;
}

void SystemData_FreeTable(u32 idx)
{
    u32 n = idx;
    if (n > 0x2d) n = 0x2d;
    if (gSystemDataTables[n].value == 0) return;
    Mem_Free(gSystemDataTables[n].value);
    gSystemDataTables[n].value = 0;
}

void *SystemData_GetTable(u32 idx)
{
    u32 n = idx;
    if (n > 0x2d) n = 0x2d;
    if (gSystemDataPendingRequests[n].value != 0) return 0;
    return (void *)gSystemDataTables[n].value;
}

void SystemData_LoadInitialTables(void)
{
    gSystemDataArchiveIndex = UiResource_LoadFileByMode(gSystemDataRomIndexPath, 7, 0);
    SystemData_LoadTable(0, -1);
    SystemData_LoadTable(1, -1);
    SystemData_LoadTable(0x10, -1);
    SystemData_LoadTable(0x11, -1);
    SystemData_LoadTable(0x12, -1);
    SystemData_LoadTable(4, -1);
    SystemData_LoadTable(6, -1);
    SystemData_LoadTable(7, -1);
    SystemData_LoadTable(0x24, -1);
    SystemData_LoadTable(0x18, -1);
    SystemData_LoadTable(0x13, -1);
    SystemData_LoadTable(0x20, -1);
}
