#include "file_entry_slot.h"
extern u32 gBattleScriptProgramPathTable[];
extern u32 File_OpenForRead(u32 path, u32 *sizeOut, u32 task);
extern void FileEntry_Close(FileEntrySlot *entry);
s32 Battle_GetMaxScriptProgramFileSize(s32 task)
{
    u32 i;
    s32 maxFileSize;
    u32 *programPathEntry;
    u32 fileSize;
    maxFileSize = 0;
    i = maxFileSize;
    programPathEntry = gBattleScriptProgramPathTable;
    goto cond;
body:
    FileEntry_Close((FileEntrySlot *)File_OpenForRead(*programPathEntry, &fileSize, task));
    i++;
    if (maxFileSize < (s32)fileSize) maxFileSize = (s32)fileSize;
    programPathEntry++;
cond:
    if (i < 3) goto body;
    return maxFileSize;
}
