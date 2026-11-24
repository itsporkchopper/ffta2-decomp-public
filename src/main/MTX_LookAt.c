#include "types.h"

typedef struct {
    s32 x, y, z;
} Vec;

extern void VEC_Normalize(Vec *src, Vec *dst);
extern void VEC_CrossProduct(Vec *a, Vec *b, Vec *dst);
extern s32 VEC_DotProduct(Vec *a, Vec *b);

void MTX_LookAt(Vec *pos, Vec *up, Vec *target, s32 *dst) {
    Vec v;
    Vec m;
    Vec w;

    v.x = pos->x - target->x;
    v.y = pos->y - target->y;
    v.z = pos->z - target->z;
    VEC_Normalize(&v, &v);
    VEC_CrossProduct(up, &v, &m);
    VEC_Normalize(&m, &m);
    VEC_CrossProduct(&v, &m, &w);
    dst[0] = m.x;
    dst[1] = w.x;
    dst[2] = v.x;
    dst[3] = m.y;
    dst[4] = w.y;
    dst[5] = v.y;
    dst[6] = m.z;
    dst[7] = w.z;
    dst[8] = v.z;
    dst[9] = -VEC_DotProduct(pos, &m);
    dst[10] = -VEC_DotProduct(pos, &w);
    dst[11] = -VEC_DotProduct(pos, &v);
}
