#include "types.h"
extern void VEC_Subtract(void *a, s32 b, void *out);
extern s32 VEC_DotProduct(void *a, void *b);
typedef struct { s32 x, y, z; } V;
BOOL Vector_TestEndpointDiameterDiskXZ(void *a, void *b, s32 n)
{
    V v1, v2;
    VEC_Subtract(a, n, &v1);
    VEC_Subtract(b, n, &v2);
    v1.y = 0;
    v2.y = 0;
    return VEC_DotProduct(&v1, &v2) <= 0;
}
