#include "types.h"
typedef struct { u8 pad[4]; s16 f4; u8 pad2[2]; s16 f8; } A;
typedef struct { A *a; } B;
typedef struct { A *a; B *b; } C;
s16 UiElement_GetLayoutRelativeX(C *c)
{
    return c->a->f8 - c->b->a->f4;
}
