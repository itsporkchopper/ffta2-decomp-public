#include "types.h"

extern void Graphics_TraverseDisplayInstance(void *a, void *b, void *c, void *d, void *e, s32 f, s32 g, s32 h);
extern void Graphics_DrawDisplayNodeTextureRects(void);

void Graphics_DrawDisplayInstance(void *a, void *b, void *c, void *d, s32 e, s32 f)
{
    Graphics_TraverseDisplayInstance(a, b, c, d, Graphics_DrawDisplayNodeTextureRects, 0, e, f);
}
