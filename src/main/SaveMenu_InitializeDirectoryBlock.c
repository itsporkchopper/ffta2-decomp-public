#include "types.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void SaveMenu_SetEncodingSeed(s32 encodingSeed);
extern u32 SaveMenu_NextEncodingByte(void);

typedef struct { u32 f0; u8 f4; u8 f5; s8 f6; s8 f7; u8 pad[0x24]; } E;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void SaveMenu_InitializeDirectoryBlock(u8 *directoryBlock, s32 saveSlotIndex, u8 secondaryPayloadIndex)
{
    s32 i;
    E *payloadEntry;
    MI_CpuFill8(directoryBlock, 0, 0xdc);
    i = 0;
    goto c;
b:
    payloadEntry = (E *)(directoryBlock + 0x2c + i * 0x2c);
    payloadEntry->f4 = 0;
    payloadEntry->f5 = 1;
    payloadEntry->f6 = -1;
    payloadEntry->f7 = -1;
    *(u32 *)(directoryBlock + 0x2c + i * 0x2c) = 0x12345678;
    i++;
c:
    if (i < 4) goto b;
    directoryBlock[0x30] = 1;
    directoryBlock[0x31] = 0;
    *(s8 *)(directoryBlock + 0x32) = saveSlotIndex;
    directoryBlock[0x33] = secondaryPayloadIndex;
    *(u32 *)(directoryBlock + 4) = 1;
    *(u16 *)(directoryBlock + 8) = 2;
    if (saveSlotIndex != 2) *(s8 *)(directoryBlock + 0xa) = saveSlotIndex;
    SaveMenu_SetEncodingSeed(5);
    i = 0;
    goto c2;
b2:
    directoryBlock[i + 0xc] = SaveMenu_NextEncodingByte();
    i++;
c2:
    if (i < 0x20) goto b2;
}
