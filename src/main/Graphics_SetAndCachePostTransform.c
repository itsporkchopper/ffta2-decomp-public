#include "graphics_cached_transform_storage.h"

extern u8 gGraphicsCachedInputTransformMatrix[];
extern void MI_CpuCopy8(u8 *d, u8 *s, s32 n);
extern void Graphics_SetCurrentTransformWithPostMatrix(u8 *source);
extern void Graphics_CopyCurrentTransformMatrix(u8 *destination);

void Graphics_SetAndCachePostTransform(u8 *postMatrix)
{
    MI_CpuCopy8(postMatrix, gGraphicsCachedInputTransformMatrix, 0x40);
    Graphics_SetCurrentTransformWithPostMatrix(postMatrix);
    Graphics_CopyCurrentTransformMatrix((u8 *)&gGraphicsCachedCombinedTransformMatrix);
}
