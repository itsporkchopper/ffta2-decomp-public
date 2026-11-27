#include "types.h"
extern struct { s8 a; s8 b; } gEfxSharedAttachmentOffsetX[];
void Curve_GetSharedAttachmentOffset(u32 i, s8 *x, s8 *y)
{
    if (i >= 1) i = 0;
    *x = gEfxSharedAttachmentOffsetX[i].a;
    *y = gEfxSharedAttachmentOffsetX[i].b;
}
