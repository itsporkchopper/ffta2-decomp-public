#include "types.h"
typedef struct { u8 pad[4]; u8 f4; } A;
typedef struct { u8 pad[4]; u32 *f4; } B;
typedef struct { A *a; B *b; } C;
u32 UiElement_GetFollowingElement(C *c, u32 i)
{
    return c->b->f4[c->a->f4 + 1 + i];
}
