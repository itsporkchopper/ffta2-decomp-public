#include "types.h"

typedef struct { s32 x, y, z; } V;

void VEC_Subtract(V *a, V *b, V *r)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}
