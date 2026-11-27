#include "types.h"

extern u8 *SaveData_GetMainBlock(void);
extern u8 *SaveData_GetMetadata(void);
extern s32 Text_GetEncodedGlyphLimit(void);

#pragma opt_lifetimes off
#pragma opt_propagation off
void SaveMenu_SanitizeMetadataByteArrays(void)
{
    u8 *metadataBytes;
    s32 byteLimit;
    s32 i;

    SaveData_GetMainBlock();
    metadataBytes = SaveData_GetMetadata() + 0x18;
    byteLimit = Text_GetEncodedGlyphLimit();
    i = 0;
    goto c1;
b1:
    if (metadataBytes[i] >= byteLimit) metadataBytes[i] = 2;
    i++;
c1:
    if (i < 0x14) goto b1;
    metadataBytes = SaveData_GetMetadata() + 0x2c;
    i = 0;
    goto c2;
b2:
    if (metadataBytes[i] >= byteLimit) metadataBytes[i] = 2;
    i++;
c2:
    if (i < 0x14) goto b2;
}

#pragma opt_lifetimes reset

#pragma opt_propagation reset
