#include "types.h"

extern u32 data_02131450[];
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);

s32 ResourceLoad_PollEntryDataPairLoads(void)
{
    s32 i = 0;
    goto cond;
body:
    if (data_02131450[i] != 0) {
        if (FileEntry_IsDone(data_02131450[i]) == 0) {
            return 0;
        }
        FileEntry_Close(data_02131450[i]);
        data_02131450[i] = 0;
    }
    i++;
cond:
    if (i < 2) goto body;
    return 1;
}
