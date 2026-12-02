#include "efx_transform_attachment.h"

s8 gEfxSharedAttachmentOffsetX = 0;
s8 gEfxSharedAttachmentOffsetYStorage = 0;

void EfxTransform_SetSharedAttachmentOffset(u32 index, s8 x, s8 y)
{
    if (index >= 1) index = 0;
    (&gEfxSharedAttachmentOffsetX)[index * 2] = x;
    (&gEfxSharedAttachmentOffsetYStorage)[index * 2] = y;
}

void Curve_GetSharedAttachmentOffset(u32 index, s8 *x, s8 *y)
{
    if (index >= 1) index = 0;
    *x = (&gEfxSharedAttachmentOffsetX)[index * 2];
    *y = (&gEfxSharedAttachmentOffsetYStorage)[index * 2];
}
