#include "types.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 SaveMenu_ReadBackupBlocking(u32 task, u32 backupLockIdAddress, void *buf, u32 five, u32 backupOffset);
extern u32 SaveMenu_CalculateBlockChecksum(void *data, u32 n);
extern void SaveMenu_SetEncodingSeed(s32 encodingSeed);
extern u32 SaveMenu_NextEncodingByte(void);

#pragma opt_strength_reduction off
s32 SaveMenu_ReadAndDecodeSecondaryPayload(u32 task, u32 payloadIndex, u8 *payloadBuffer, u32 backupLockIdAddress)
{
    u32 i;
    u8 *payloadBytes;
    u32 storedChecksum;
    MI_CpuFill8(payloadBuffer, 0, 0x1608);
    if (SaveMenu_ReadBackupBlocking(task, backupLockIdAddress, payloadBuffer, 0x1608, payloadIndex * 0x1608 + 0x1d8 + 0xd000) != 0) return 1;
    SaveMenu_SetEncodingSeed((s8)payloadBuffer[6]);
    payloadBytes = payloadBuffer + 8;
    i = 0;
    goto c;
b:
    payloadBytes[i] = payloadBytes[i] - SaveMenu_NextEncodingByte();
    i++;
c:
    if (i < 0x1600) goto b;
    storedChecksum = *(u32 *)payloadBuffer;
    *(u32 *)payloadBuffer = 0;
    if (storedChecksum == SaveMenu_CalculateBlockChecksum(payloadBuffer, 0x1608) && *(u16 *)(payloadBuffer + 4) == 2) return 0;
    return 2;
}
