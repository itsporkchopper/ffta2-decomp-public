#include "types.h"

extern u8 gEntryDataRomIndexPath[];
extern u8 gEntryDataPakPath[];
extern u32 gResourceLoadEntryDataPayloads[];
extern u32 gResourceLoadEntryDataFileHandles[];
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern u32 UiResource_LoadFileByMode(u8 *a, s32 b, s32 c);
extern u32 *FileEntry_LoadPackedAllocatedByMode(u32 h, u8 *name, u32 idx, u32 d, s32 e, s32 f);
extern void Mem_Free(u32);

void ResourceLoad_BeginEntryDataPairLoads(u32 a, u32 b)
{
    u32 s = (u16)(a << 1);
    u32 h;
    s32 i;
    u8 *nm;

    ResourceLoad_ReleaseEntryDataPair();
    h = UiResource_LoadFileByMode(gEntryDataRomIndexPath, 7, 0);
    i = 0;
    nm = gEntryDataPakPath;
    goto cond;
body:
    {
        u32 *p = FileEntry_LoadPackedAllocatedByMode(h, nm, i + s, b, 1, 1);
        gResourceLoadEntryDataPayloads[i] = p[4];
        gResourceLoadEntryDataFileHandles[i] = (u32)p;
        i++;
    }
cond:
    if (i < 2) goto body;
    if (h == 0) {
        return;
    }
    Mem_Free(h);
}
