#include "types.h"

typedef struct FsArchiveState {
    u8 pad0[0x54];
    u32 archiveProc, procCommandMask;
} FsArchiveState;

void FS_SetArchiveProc(FsArchiveState *archive, u32 archiveProc, u32 procCommandMask)
{
    if (procCommandMask == 0) {
        archiveProc = 0;
    } else if (archiveProc == 0) {
        procCommandMask = 0;
    }
    archive->archiveProc = archiveProc;
    archive->procCommandMask = procCommandMask;
}
