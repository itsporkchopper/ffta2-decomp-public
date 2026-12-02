#include "types.h"
typedef struct { u8 pad[4]; u16 layoutCount; } UiResourceHeaderView;
u32 UiResource_GetTextureNameCount(u8 *resourceData) {
    u32 lookupTableEndOffset;
    u32 nameTableOffset;
    lookupTableEndOffset = ((UiResourceHeaderView *)resourceData)->layoutCount << 2;
    lookupTableEndOffset += 6;
    nameTableOffset = *(u16 *)(resourceData + lookupTableEndOffset);
    if (nameTableOffset == 0) {
        return 0;
    }
    return resourceData[nameTableOffset];
}
