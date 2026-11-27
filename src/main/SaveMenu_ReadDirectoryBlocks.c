#include "types.h"

extern s32 SaveMenu_ReadBackupBlocking(s32 a, void *b, void *c, s32 d, s32 e);

s32 SaveMenu_ReadDirectoryBlocks(s32 a, void *b, void *c)
{
    return SaveMenu_ReadBackupBlocking(a, c, b, 0x1b8, 0);
}
