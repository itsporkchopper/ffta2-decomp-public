#include "types.h"
typedef struct { s32 x, y, z; } V;
void VEC_CrossProduct(V *a, V *b, V *r)
{
    s32 x = (s32)(((s64)a->y * b->z - (s64)a->z * b->y + 0x800) >> 12);
    s32 y = (s32)(((s64)a->z * b->x - (s64)a->x * b->z + 0x800) >> 12);
    s32 z = (s32)(((s64)a->x * b->y - (s64)a->y * b->x + 0x800) >> 12);
    r->x = x; r->y = y; r->z = z;
}
