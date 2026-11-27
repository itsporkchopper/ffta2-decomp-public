#include "types.h"

extern u32 gResourceLoadEntryDataPayloads[];
extern u32 data_02131450[];
extern void FileEntry_Close(u32);
extern void Mem_Free(u32);

void ResourceLoad_ReleaseEntryDataPair(void)
{
    s32 i = 0;
    goto cond;
body:
    if (data_02131450[i] != 0) {
        FileEntry_Close(data_02131450[i]);
        data_02131450[i] = 0;
    }
    if (gResourceLoadEntryDataPayloads[i] != 0) {
        Mem_Free(gResourceLoadEntryDataPayloads[i]);
        gResourceLoadEntryDataPayloads[i] = 0;
    }
    i++;
cond:
    if (i < 2) goto body;
}
