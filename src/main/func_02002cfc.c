#include "types.h"

typedef struct { s32 x, y, z; } V;

void func_02002cfc(V *a, V *b, V *r)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}
