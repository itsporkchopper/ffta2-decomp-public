#include "types.h"
typedef struct { s32 a, b, c, d; } R;
typedef struct { s16 x, y; } P;
void func_020ee69c(R *r, P *p)
{
    r->a = p->x - 4;
    r->b = r->a + 8;
    r->c = p->y - 4;
    r->d = r->c + 8;
}
