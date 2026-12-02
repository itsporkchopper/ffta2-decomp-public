#include "types.h"
typedef struct { s16 a, b, c, d; } R;
BOOL Map_IntersectsViewportRectangle(R *viewAndLayerOffset, R *bounds)
{
    s32 viewportMinimumX = viewAndLayerOffset->a - viewAndLayerOffset->c;
    s32 viewportMinimumY = viewAndLayerOffset->b - viewAndLayerOffset->d;
    if (bounds->c <= viewportMinimumX) return 0;
    if (bounds->d <= viewportMinimumY) return 0;
    if (bounds->a >= viewportMinimumX + 0x100) return 0;
    return bounds->b < viewportMinimumY + 0xc0;
}
