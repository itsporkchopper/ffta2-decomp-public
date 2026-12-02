#include "types.h"

extern s32 FileEntry_IsDone(s32 entry);
extern void FileEntry_Close(s32 slot);

s32 FileEntry_PollAndCloseArray(s32 *fileEntryAddresses, s32 entryCount)
{
    s32 entryIndex = 0;
    s32 allEntriesDone = 1;
    goto cond;
body:
    if (fileEntryAddresses[entryIndex] != 0) {
        if (FileEntry_IsDone(fileEntryAddresses[entryIndex]) == 0) {
            allEntriesDone = 0;
        } else {
            FileEntry_Close(fileEntryAddresses[entryIndex]);
            fileEntryAddresses[entryIndex] = 0;
        }
    }
    entryIndex++;
cond:
    if (entryIndex < entryCount) goto body;
    return allEntriesDone;
}
