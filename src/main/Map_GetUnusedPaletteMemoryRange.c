#include "types.h"
typedef struct { u8 pad[0xe0]; u16 paletteMemoryBase, paletteMemoryUsedSize, paletteMemoryTotalSize; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
BOOL Map_GetUnusedPaletteMemoryRange(u32 *rangeStartOut, u32 *rangeSizeOut)
{
    if (Map_IsLoaded() == 0) return 0;
    if (rangeStartOut != 0) *rangeStartOut = gMapControl->paletteMemoryBase + gMapControl->paletteMemoryUsedSize;
    if (rangeSizeOut != 0) *rangeSizeOut = gMapControl->paletteMemoryTotalSize - gMapControl->paletteMemoryUsedSize;
    return 1;
}
