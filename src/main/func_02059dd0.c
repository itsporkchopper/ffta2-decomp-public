#include "types.h"
extern s32 func_02003124(void *a, void *b);
extern s32 func_02002b60(s32 a, s32 b);
typedef struct { s32 x, y, z; } V;
s32 func_02059dd0(s32 ang, V *a, V *b)
{
    V v1, v2;
    v1 = *a;
    v2 = *b;
    v1.y = 0;
    v2.y = 0;
    return (func_02002b60(ang - func_02003124(&v1, &v2), 0x10000) >> 12) & 3;
}
