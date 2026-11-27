#include "types.h"
extern struct { s8 a; s8 b; } data_02128b6c[];
void Curve_GetSharedAttachmentOffset(u32 i, s8 *x, s8 *y)
{
    if (i >= 1) i = 0;
    *x = data_02128b6c[i].a;
    *y = data_02128b6c[i].b;
}
