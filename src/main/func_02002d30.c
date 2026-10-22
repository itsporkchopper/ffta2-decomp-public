#include "types.h"

typedef struct { s32 x, y, z; } V;

void func_02002d30(V *a, V *b, V *r)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}
