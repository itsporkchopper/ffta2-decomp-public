#include "types.h"

extern u32 gResourceLoadEntryDataFileHandles[];
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);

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
