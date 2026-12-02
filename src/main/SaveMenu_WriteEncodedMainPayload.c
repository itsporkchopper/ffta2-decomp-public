#include "types.h"

extern s32 SaveMenu_WriteBackupBlocking(u32 task, u32 backupLockIdAddress, u32 buf, u32 byteCount, u32 backupOffset);

s32 SaveMenu_WriteEncodedMainPayload(u32 task, u32 payloadIndex, u32 encodedPayload, u32 backupLockIdAddress)
{
    return SaveMenu_WriteBackupBlocking(task, backupLockIdAddress, encodedPayload, 0x3408, payloadIndex * 0x3408 + 0x1b8);
}
