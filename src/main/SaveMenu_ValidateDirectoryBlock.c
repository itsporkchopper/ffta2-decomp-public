#include "types.h"

extern void SaveMenu_SetEncodingSeed(s32 encodingSeed);
extern u32 SaveMenu_NextEncodingByte(void);
extern u32 SaveMenu_CalculateBlockChecksum(void *data, u32 n);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off

BOOL SaveMenu_ValidateDirectoryBlock(u8 *directoryBlock, s32 *errorCode)
{
    s32 i;
    if (errorCode != 0) *errorCode = 0;
    SaveMenu_SetEncodingSeed(5);
    i = 0;
    goto c1;
b1:
    if (*(u8 *)(directoryBlock + i + 0xc) != SaveMenu_NextEncodingByte()) {
        if (errorCode != 0) *errorCode = 1;
        return 0;
    }
    i++;
c1:
    if (i < 0x20) goto b1;
    i = *(u32 *)directoryBlock;
    *(u32 *)directoryBlock = 0;
    if (i != SaveMenu_CalculateBlockChecksum(directoryBlock, 0xdc)) {
        if (errorCode != 0) *errorCode = 3;
        return 0;
    }
    i = 0;
    goto c;
b:
    if (*(s8 *)(directoryBlock + i * 0x2c + 0x31) != 0) goto d;
    i++;
c:
    if (i < 4) goto b;
d:
    if (i == 4) {
        if (errorCode != 0) *errorCode = 2;
        return 0;
    }
    return 1;
}
