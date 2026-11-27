#include "types.h"

typedef struct { s16 a; s16 b; s16 c; s16 d; } R;
typedef struct { u8 pad[0x8c]; s16 x; s16 y; s16 w; s16 h; } O;

void MenuWidget_GetMaskedIconGridBounds(O *o, R *r)
{
    if (o == 0 || r == 0) {
        return;
    }
    r->a = 0;
    r->b = 0;
    r->c = o->w * 20;
    r->c += o->x * 2;
    r->d = o->h * 20;
    r->d += o->y * 2;
}
