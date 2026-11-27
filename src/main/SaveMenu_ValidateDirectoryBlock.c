#include "types.h"

extern void SaveMenu_SetEncodingSeed(s32 a);
extern u32 SaveMenu_NextEncodingByte(void);
extern u32 SaveMenu_CalculateBlockChecksum(void *p, u32 n);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off

BOOL SaveMenu_ValidateDirectoryBlock(u8 *p, s32 *err)
{
    s32 i;
    if (err != 0) *err = 0;
    SaveMenu_SetEncodingSeed(5);
    i = 0;
    goto c1;
b1:
    if (*(u8 *)(p + i + 0xc) != SaveMenu_NextEncodingByte()) {
        if (err != 0) *err = 1;
        return 0;
    }
    i++;
c1:
    if (i < 0x20) goto b1;
    i = *(u32 *)p;
    *(u32 *)p = 0;
    if (i != SaveMenu_CalculateBlockChecksum(p, 0xdc)) {
        if (err != 0) *err = 3;
        return 0;
    }
    i = 0;
    goto c;
b:
    if (*(s8 *)(p + i * 0x2c + 0x31) != 0) goto d;
    i++;
c:
    if (i < 4) goto b;
d:
    if (i == 4) {
        if (err != 0) *err = 2;
        return 0;
    }
    return 1;
}
