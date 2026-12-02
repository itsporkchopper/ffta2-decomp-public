#include "types.h"

extern u32 SaveMenu_CalculateBlockChecksum(void *data, u32 n);
extern s32 SaveMenu_WriteBackupBlocking(u32 task, u32 backupLockIdAddress, void *buf, u32 byteCount, u32 backupOffset);

s32 SaveMenu_WriteDirectoryBlock(u32 task, u32 *directoryBlock, u32 directoryIndex, u32 backupLockIdAddress)
{
    *directoryBlock = 0;
    *directoryBlock = SaveMenu_CalculateBlockChecksum(directoryBlock, 0xdc);
    return SaveMenu_WriteBackupBlocking(task, backupLockIdAddress, directoryBlock, 0xdc, directoryIndex * 0xdc);
}
