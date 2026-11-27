#include "types.h"

typedef struct { u8 pad[0x1c]; s16 a; s16 b; u8 pad2[0x94 - 0x20]; s16 c; s16 d; s16 e; s16 f; } O;

void MenuWidget_SetListHostScrollOffset(O *o, s16 x, s16 y)
{
    if (o == 0) {
        return;
    }
    o->a = x;
    o->b = y;
    o->c = -x;
    o->e = o->c + 0x100;
    o->d = -y;
    o->f = o->d + 0xc0;
}
