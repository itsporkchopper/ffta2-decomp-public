#include "types.h"

extern void Graphics_TraverseDisplayInstance(void *a, void *b, void *c, void *d, void *e, s32 f, s32 g, s32 h);
extern void func_020ea1f8(void);

void Graphics_DrawDisplayInstance(void *a, void *b, void *c, void *d, s32 e, s32 f)
{
    Graphics_TraverseDisplayInstance(a, b, c, d, func_020ea1f8, 0, e, f);
}
