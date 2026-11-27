#include "types.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 SaveMenu_ReadBackupBlocking(u32 a, u32 b, void *c, u32 d, u32 e);
extern u32 SaveMenu_CalculateBlockChecksum(void *p, u32 n);
extern void SaveMenu_SetEncodingSeed(s32 a);
extern u32 SaveMenu_NextEncodingByte(void);

#pragma opt_strength_reduction off
s32 SaveMenu_ReadAndDecodeSecondaryPayload(u32 a, u32 idx, u8 *buf, u32 d)
{
    u32 i;
    u8 *q;
    u32 sum;
    MI_CpuFill8(buf, 0, 0x1608);
    if (SaveMenu_ReadBackupBlocking(a, d, buf, 0x1608, idx * 0x1608 + 0x1d8 + 0xd000) != 0) return 1;
    SaveMenu_SetEncodingSeed((s8)buf[6]);
    q = buf + 8;
    i = 0;
    goto c;
b:
    q[i] = q[i] - SaveMenu_NextEncodingByte();
    i++;
c:
    if (i < 0x1600) goto b;
    sum = *(u32 *)buf;
    *(u32 *)buf = 0;
    if (sum == SaveMenu_CalculateBlockChecksum(buf, 0x1608) && *(u16 *)(buf + 4) == 2) return 0;
    return 2;
}
