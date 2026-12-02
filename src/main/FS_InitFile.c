#include "types.h"

typedef struct {
    u32 prev, next, archive, flags, command, f14, f18, f1c;
} FsFileState;

void FS_InitFile(FsFileState *file)
{
    file->prev = 0;
    file->next = 0;
    file->f1c = 0;
    file->f18 = 0;
    file->archive = 0;
    file->command = 0xe;
    file->flags = 0;
}
