#include "types.h"

typedef struct {
    u8 pad[8];
    u32 f8;
} T;

extern void Graphics_TraverseAnimatedDisplayNodes(void *a, void *b, u32 c, void *d, void *e, s32 f, s32 g, s32 h, s32 i, s32 j);

void Graphics_TraverseDisplayInstance(T *t, void *b, void *c, void *d, s32 e, s32 f, s32 g, s32 h)
{
    Graphics_TraverseAnimatedDisplayNodes(t, b, t->f8, c, d, 0x1f, e, f, g, h);
}
