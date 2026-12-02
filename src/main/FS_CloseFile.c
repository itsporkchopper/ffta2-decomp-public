#include "types.h"

typedef struct FsFileView {
    u8 pad0[8];
    u32 f8;
    u32 fc;
    u32 f10;
} FsFileView;

extern u32 FSi_SendCommand(FsFileView *, u32);

BOOL FS_CloseFile(FsFileView *file)
{
    if (FSi_SendCommand(file, 8) == 0) {
        return 0;
    }
    file->f8 = 0;
    file->f10 = 0xe;
    file->fc &= ~0x30;
    return 1;
}
