#include "types.h"
#pragma opt_propagation off
typedef struct { u8 pad[4]; u16 layoutCount; } UiResourceHeaderView;
u8 *UiResource_GetTextureNameEntry(u8 *resourceData, s32 entryIndex) {
    u32 nameTableOffset;
    u32 lookupTableEndOffset;
    u8 i;
    u32 entryLength;
    if (entryIndex == 0xf) {
        return 0;
    }
    lookupTableEndOffset = ((UiResourceHeaderView *)resourceData)->layoutCount << 2;
    lookupTableEndOffset += 6;
    nameTableOffset = *(u16 *)(resourceData + lookupTableEndOffset);
    if (nameTableOffset == 0) {
        return 0;
    }
    resourceData = resourceData + nameTableOffset + 1;
    i = 0;
    goto cond;
body:
    entryLength = resourceData[0];
    i = i + 1;
    resourceData += entryLength + 1;
cond:
    if (i < entryIndex) goto body;
    return resourceData;
}
