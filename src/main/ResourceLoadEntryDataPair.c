#include "types.h"

u32 gResourceLoadEntryDataFileHandles[2];
u32 gResourceLoadEntryDataPayloads[2];

extern u8 gEntryDataRomIndexPath[];
extern u8 gEntryDataPakPath[];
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

extern void FileEntry_Close(u32);

void ResourceLoad_ReleaseEntryDataPair(void)
{
    s32 i = 0;
    goto cond;
body:
    if (gResourceLoadEntryDataFileHandles[i] != 0) {
        FileEntry_Close(gResourceLoadEntryDataFileHandles[i]);
        gResourceLoadEntryDataFileHandles[i] = 0;
    }
    if (gResourceLoadEntryDataPayloads[i] != 0) {
        Mem_Free(gResourceLoadEntryDataPayloads[i]);
        gResourceLoadEntryDataPayloads[i] = 0;
    }
    i++;
cond:
    if (i < 2) goto body;
}

extern s32 FileEntry_IsDone(u32);

s32 ResourceLoad_PollEntryDataPairLoads(void)
{
    s32 i = 0;
    goto cond;
body:
    if (gResourceLoadEntryDataFileHandles[i] != 0) {
        if (FileEntry_IsDone(gResourceLoadEntryDataFileHandles[i]) == 0) {
            return 0;
        }
        FileEntry_Close(gResourceLoadEntryDataFileHandles[i]);
        gResourceLoadEntryDataFileHandles[i] = 0;
    }
    i++;
cond:
    if (i < 2) goto body;
    return 1;
}


u32 ResourceLoad_GetEntryDataHeader(void)
{
    return gResourceLoadEntryDataPayloads[0];
}


u32 ResourceLoad_GetEntryTemplateData(void)
{
    return gResourceLoadEntryDataPayloads[1];
}
