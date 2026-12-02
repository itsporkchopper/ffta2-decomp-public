#include "types.h"

u32 gResourceLoadEntryDataFileHandles[2];
u32 gResourceLoadEntryDataPayloads[2];

extern u8 gEntryDataRomIndexPath[];
extern u8 gEntryDataPakPath[];
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern u32 UiResource_LoadFileByMode(u8 *path, s32 heapId, s32 mode);
extern u32 *FileEntry_LoadPackedAllocatedByMode(u32 packedIndexAddress, u8 *name, u32 idx, u32 heapId, s32 mode, s32 queuePartition);
extern void Mem_Free(u32);

void ResourceLoad_BeginEntryDataPairLoads(u32 entryPairIndex, u32 heapId)
{
    u32 entryBaseIndex = (u16)(entryPairIndex << 1);
    u32 packedIndexAddress;
    s32 i;
    u8 *entryName;

    ResourceLoad_ReleaseEntryDataPair();
    packedIndexAddress = UiResource_LoadFileByMode(gEntryDataRomIndexPath, 7, 0);
    i = 0;
    entryName = gEntryDataPakPath;
    goto cond;
body:
    {
        u32 *loadedEntry = FileEntry_LoadPackedAllocatedByMode(packedIndexAddress, entryName, i + entryBaseIndex, heapId, 1, 1);
        gResourceLoadEntryDataPayloads[i] = loadedEntry[4];
        gResourceLoadEntryDataFileHandles[i] = (u32)loadedEntry;
        i++;
    }
cond:
    if (i < 2) goto body;
    if (packedIndexAddress == 0) {
        return;
    }
    Mem_Free(packedIndexAddress);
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
    s32 fileHandleIndex = 0;
    goto cond;
body:
    if (gResourceLoadEntryDataFileHandles[fileHandleIndex] != 0) {
        if (FileEntry_IsDone(gResourceLoadEntryDataFileHandles[fileHandleIndex]) == 0) {
            return 0;
        }
        FileEntry_Close(gResourceLoadEntryDataFileHandles[fileHandleIndex]);
        gResourceLoadEntryDataFileHandles[fileHandleIndex] = 0;
    }
    fileHandleIndex++;
cond:
    if (fileHandleIndex < 2) goto body;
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
