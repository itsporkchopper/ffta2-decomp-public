#include "types.h"

extern s32 SaveMenu_WriteBackupBlocking(u32 task, u32 backupLockIdAddress, u32 buf, u32 byteCount, u32 backupOffset);

s32 SaveMenu_WriteSlotDataBlock(u32 task, u32 payloadIndex, u32 payloadBuffer, u32 backupLockIdAddress)
{
    return SaveMenu_WriteBackupBlocking(task, backupLockIdAddress, payloadBuffer, 0x1608, payloadIndex * 0x1608 + 0xd1d8);
}
