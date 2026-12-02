#include "types.h"

typedef struct FsFileState {
    u8 pad0[0xc];
    u32 flags;
    u8 pad10[0x18];
    s32 fileBottom;
    s32 filePosition;
    u32 readDst;
    s32 requestedLength;
    s32 readLength;
} FsFileState;

extern u32 FSi_SendCommand(FsFileState *, u32);
extern s32 FS_WaitAsync(FsFileState *);

s32 FSi_ReadFileCore(FsFileState *file, u32 destination, s32 length, s32 isAsync)
{
    s32 startPosition = file->filePosition;
    s32 remaining = file->fileBottom - startPosition;
    s32 requestedLength = length;

    file->readDst = destination;
    if (length > remaining) {
        length = remaining;
    }
    if (length < 0) {
        length = 0;
    }
    file->requestedLength = requestedLength;
    file->readLength = length;
    if (isAsync == 0) {
        file->flags |= 4;
    }
    FSi_SendCommand(file, 0);
    if (isAsync == 0) {
        if (FS_WaitAsync(file) != 0) {
            length = file->filePosition - startPosition;
        } else {
            length = -1;
        }
    }
    return length;
}
