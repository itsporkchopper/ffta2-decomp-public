#include "types.h"

typedef struct { u32 f[18]; } FsFileView;

extern void FS_InitFile(FsFileView *);
extern u32 FSi_FindPath(FsFileView *, u32, u32, u32);

BOOL FS_ConvertPathToFileID(u32 fileIdOut, u32 path)
{
    FsFileView file;
    FS_InitFile(&file);
    return FSi_FindPath(&file, path, fileIdOut, 0) != 0;
}
