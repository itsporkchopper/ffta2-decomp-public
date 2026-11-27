#include "types.h"

extern u8 gFileEntryBlockingFile[];
extern void FS_OpenFile(u8 *s, u32 v);
extern void FS_ReadFile(u8 *s, u32 a, u32 b);
extern void FS_CloseFile(u8 *s);

void FileEntry_ReadFileBlocking(u32 v, u32 a, u32 b)
{
    FS_OpenFile(gFileEntryBlockingFile, v);
    FS_ReadFile(gFileEntryBlockingFile, a, b);
    FS_CloseFile(gFileEntryBlockingFile);
}
