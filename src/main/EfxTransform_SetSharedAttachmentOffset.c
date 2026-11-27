#include "types.h"
extern struct { s8 a; s8 b; } gEfxSharedAttachmentOffsetX[];
void EfxTransform_SetSharedAttachmentOffset(u32 i, s8 x, s8 y)
{
    if (i >= 1) i = 0;
    gEfxSharedAttachmentOffsetX[i].a = x;
    gEfxSharedAttachmentOffsetX[i].b = y;
}
