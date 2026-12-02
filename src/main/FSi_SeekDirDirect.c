#include "types.h"
typedef struct { u8 pad0[8]; u32 archive; u32 flags; u8 pad10[0x20]; u32 requestedArchive; u16 requestedOwnId; u16 requestedIndex; u32 requestedPosition; } FsFileState;
extern void FSi_TranslateCommand(FsFileState *, u32);
void FSi_SeekDirDirect(FsFileState *file, u32 dirId) {
    file->flags |= 4;
    file->requestedArchive = file->archive;
    file->requestedPosition = 0;
    file->requestedIndex = 0;
    file->requestedOwnId = dirId;
    FSi_TranslateCommand(file, 2);
}
