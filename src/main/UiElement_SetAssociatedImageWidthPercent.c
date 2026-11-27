#include "types.h"
extern u32 UiImage_SetWidthPercent(u32, u32);
typedef struct { u8 pad[4]; u8 f4; } A;
typedef struct { u8 pad[4]; u32 *f4; } B;
typedef struct { A *a; B *b; } C;
u32 UiElement_SetAssociatedImageWidthPercent(C *c, u32 x)
{
    u32 *t = c->b->f4 + (c->a->f4 + 1);
    return UiImage_SetWidthPercent(t[3], x);
}
