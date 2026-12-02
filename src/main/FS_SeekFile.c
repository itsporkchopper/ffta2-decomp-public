#include "types.h"

typedef struct FsFileView {
    u8 pad0[0x24];
    s32 fileTop;
    s32 fileBottom;
    s32 filePosition;
} FsFileView;

BOOL FS_SeekFile(FsFileView *file, s32 position, s32 mode)
{
    switch (mode) {
    case 0:
        position += file->fileTop;
        break;
    case 1:
        position += file->filePosition;
        break;
    case 2:
        position += file->fileBottom;
        break;
    default:
        return 0;
    }
    if (position < file->fileTop) {
        position = file->fileTop;
    }
    if (position > file->fileBottom) {
        position = file->fileBottom;
    }
    file->filePosition = position;
    return 1;
}
