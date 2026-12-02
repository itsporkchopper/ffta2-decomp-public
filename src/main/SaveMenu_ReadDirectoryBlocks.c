#include "types.h"

extern s32 SaveMenu_ReadBackupBlocking(s32 task, void *backupLockIdAddress, void *buf, s32 five, s32 backupOffset);

s32 SaveMenu_ReadDirectoryBlocks(s32 task, void *directoryBlocksOut, void *backupLockIdAddress)
{
    return SaveMenu_ReadBackupBlocking(task, backupLockIdAddress, directoryBlocksOut, 0x1b8, 0);
}
