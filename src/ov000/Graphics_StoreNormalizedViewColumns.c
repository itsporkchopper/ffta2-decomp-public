#include "types.h"

typedef struct { s32 x, y, z; } V3;
extern void VEC_Normalize(V3 *, V3 *);
extern u16 gGraphicsNormalizedFirstColumn[3];
extern u16 gGraphicsNormalizedSecondColumn[3];
extern s32 gGraphicsNormalizedThirdColumn[3];

static inline void set(V3 *v, s32 x, s32 y, s32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void Graphics_StoreNormalizedViewColumns(s32 *s) {
    V3 v;
    set(&v, s[0], s[3], s[6]);
    VEC_Normalize(&v, &v);
    gGraphicsNormalizedFirstColumn[0] = v.x;
    gGraphicsNormalizedFirstColumn[1] = v.y;
    gGraphicsNormalizedFirstColumn[2] = v.z;
    set(&v, s[1], s[4], s[7]);
    VEC_Normalize(&v, &v);
    gGraphicsNormalizedSecondColumn[0] = v.x;
    gGraphicsNormalizedSecondColumn[1] = v.y;
    gGraphicsNormalizedSecondColumn[2] = v.z;
    set(&v, s[2], s[5], s[8]);
    VEC_Normalize(&v, &v);
    gGraphicsNormalizedThirdColumn[0] = v.x;
    gGraphicsNormalizedThirdColumn[1] = v.y;
    gGraphicsNormalizedThirdColumn[2] = v.z;
}
