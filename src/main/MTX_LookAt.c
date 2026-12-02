#include "types.h"

typedef struct {
    s32 x, y, z;
} Vec;

extern void VEC_Normalize(Vec *src, Vec *dst);
extern void VEC_CrossProduct(Vec *firstVector, Vec *secondVector, Vec *dst);
extern s32 VEC_DotProduct(Vec *firstVector, Vec *secondVector);

void MTX_LookAt(Vec *eyePosition, Vec *upVector, Vec *targetPosition, s32 *viewMatrixOut) {
    Vec viewBackward;
    Vec viewRight;
    Vec viewUp;

    viewBackward.x = eyePosition->x - targetPosition->x;
    viewBackward.y = eyePosition->y - targetPosition->y;
    viewBackward.z = eyePosition->z - targetPosition->z;
    VEC_Normalize(&viewBackward, &viewBackward);
    VEC_CrossProduct(upVector, &viewBackward, &viewRight);
    VEC_Normalize(&viewRight, &viewRight);
    VEC_CrossProduct(&viewBackward, &viewRight, &viewUp);
    viewMatrixOut[0] = viewRight.x;
    viewMatrixOut[1] = viewUp.x;
    viewMatrixOut[2] = viewBackward.x;
    viewMatrixOut[3] = viewRight.y;
    viewMatrixOut[4] = viewUp.y;
    viewMatrixOut[5] = viewBackward.y;
    viewMatrixOut[6] = viewRight.z;
    viewMatrixOut[7] = viewUp.z;
    viewMatrixOut[8] = viewBackward.z;
    viewMatrixOut[9] = -VEC_DotProduct(eyePosition, &viewRight);
    viewMatrixOut[10] = -VEC_DotProduct(eyePosition, &viewUp);
    viewMatrixOut[11] = -VEC_DotProduct(eyePosition, &viewBackward);
}
