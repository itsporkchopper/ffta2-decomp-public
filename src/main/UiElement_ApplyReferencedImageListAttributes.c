#include "types.h"

typedef struct A { u8 pad[4]; u8 f4; } A;
typedef struct B { u8 pad[4]; u32 f4; } B;
typedef struct O {
    A *a;
    B *b;
    u8 pad[0x1e - 8];
    u16 f1e;
} O;

extern u32 UiElement_ApplyImageListAttributes(u32 *p, u32 n, u32 m, u32 v);

u32 UiElement_ApplyReferencedImageListAttributes(O *o, u32 m, u32 v)
{
    if (o == 0) return -1;
    return UiElement_ApplyImageListAttributes((u32 *)o->b->f4 + (o->a->f4 + 1), o->f1e, m, v);
}
