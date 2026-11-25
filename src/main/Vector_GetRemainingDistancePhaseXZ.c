#include "types.h"
extern s32 VEC_Distance(void *a, void *b);
extern s32 FX_Div(s32 a, s32 b);
typedef struct { s32 x, y, z; } V;
s32 Vector_GetRemainingDistancePhaseXZ(s32 ang, V *a, V *b)
{
    V v1, v2;
    v1 = *a;
    v2 = *b;
    v1.y = 0;
    v2.y = 0;
    return (FX_Div(ang - VEC_Distance(&v1, &v2), 0x10000) >> 12) & 3;
}
