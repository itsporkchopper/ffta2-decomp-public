#include "types.h"

typedef struct {
    u8 pad[0x24];
    s32 a;
    s32 b;
} S;
extern S gFileEntryBlockingFile;
extern void FS_OpenFile(S *s, u32 v);
extern void FS_CloseFile(S *s);

s32 FileEntry_GetFileSizeByPath(u32 v)
{
    s32 d;
    FS_OpenFile(&gFileEntryBlockingFile, v);
    d = gFileEntryBlockingFile.b - gFileEntryBlockingFile.a;
    FS_CloseFile(&gFileEntryBlockingFile);
    return d;
}
