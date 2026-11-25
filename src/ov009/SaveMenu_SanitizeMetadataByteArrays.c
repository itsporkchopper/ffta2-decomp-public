#include "types.h"

extern u8 *SaveData_GetMainBlock(void);
extern u8 *SaveData_GetMetadata(void);
extern s32 func_020845d8(void);

#pragma opt_lifetimes off
#pragma opt_propagation off
void SaveMenu_SanitizeMetadataByteArrays(void)
{
    u8 *p;
    s32 v;
    s32 i;

    SaveData_GetMainBlock();
    p = SaveData_GetMetadata() + 0x18;
    v = func_020845d8();
    i = 0;
    goto c1;
b1:
    if (p[i] >= v) p[i] = 2;
    i++;
c1:
    if (i < 0x14) goto b1;
    p = SaveData_GetMetadata() + 0x2c;
    i = 0;
    goto c2;
b2:
    if (p[i] >= v) p[i] = 2;
    i++;
c2:
    if (i < 0x14) goto b2;
}

#pragma opt_lifetimes reset

#pragma opt_propagation reset
