#include "types.h"

extern u8 gGraphicsCachedInputTransformMatrix[];
extern u8 gGraphicsCachedCombinedTransformMatrix[];
extern void MI_CpuCopy8(u8 *d, u8 *s, s32 n);
extern void Graphics_SetCurrentTransformWithPostMatrix(u8 *p);
extern void Graphics_CopyCurrentTransformMatrix(u8 *p);

void Graphics_SetAndCachePostTransform(u8 *o)
{
    MI_CpuCopy8(o, gGraphicsCachedInputTransformMatrix, 0x40);
    Graphics_SetCurrentTransformWithPostMatrix(o);
    Graphics_CopyCurrentTransformMatrix(gGraphicsCachedCombinedTransformMatrix);
}
