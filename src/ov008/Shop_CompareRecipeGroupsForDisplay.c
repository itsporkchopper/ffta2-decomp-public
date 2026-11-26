#include "types.h"

typedef struct { u8 pad[0x2b]; u8 v; } E;
typedef struct { u32 a; E *e; } P;

s32 Shop_CompareRecipeGroupsForDisplay(P *a, P *b)
{
    return a->e->v - b->e->v;
}
