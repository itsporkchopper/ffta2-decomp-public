#include "types.h"
typedef struct { u8 pad[0xd4]; u32 textureMemoryBase, textureMemoryUsedSize, textureMemoryTotalSize; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
BOOL Map_GetUnusedTextureMemoryRange(u32 *rangeStartOut, u32 *rangeSizeOut)
{
    if (Map_IsLoaded() == 0) return 0;
    if (rangeStartOut != 0) *rangeStartOut = gMapControl->textureMemoryBase + gMapControl->textureMemoryUsedSize;
    if (rangeSizeOut != 0) *rangeSizeOut = gMapControl->textureMemoryTotalSize - gMapControl->textureMemoryUsedSize;
    return 1;
}
