#include "types.h"
extern void MTX_LookAt(s32 *a, s32 *b, s32 *c, s32 *dst);
extern s32 MTX_Inverse43(s32 *src, s32 *dst);
extern void Quaternion_FromMatrix33Fx32(void *self, s32 *m);
void Quaternion_FromLookAtFx32(void *self, s32 *a, s32 *b, s32 *c) {
    s32 m[12];
    MTX_LookAt(a, b, c, m);
    m[11] = 0;
    m[10] = 0;
    m[9] = 0;
    MTX_Inverse43(m, m);
    Quaternion_FromMatrix33Fx32(self, m);
}
