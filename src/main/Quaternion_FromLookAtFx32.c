#include "types.h"
extern void MTX_LookAt(s32 *a, s32 *b, s32 *c, s32 *dst);
extern s32 MTX_Inverse43(s32 *src, s32 *dst);
extern void Quaternion_FromMatrix33Fx32(void *self, s32 *m);
void Quaternion_FromLookAtFx32(void *quaternionOut, s32 *position, s32 *up, s32 *target) {
    s32 rotationMatrix[12];
    MTX_LookAt(position, up, target, rotationMatrix);
    rotationMatrix[11] = 0;
    rotationMatrix[10] = 0;
    rotationMatrix[9] = 0;
    MTX_Inverse43(rotationMatrix, rotationMatrix);
    Quaternion_FromMatrix33Fx32(quaternionOut, rotationMatrix);
}
