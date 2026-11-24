#include "types.h"

extern void EfxTransform_EvaluateAttachedPathSecondMatrix(void *self, s32 msg);
extern void EfxTransform_EvaluateLinearPathSecondMatrix(void *self, s32 msg);
extern void EfxTransform_EvaluateThreePointPathSecondMatrix(void *self, s32 msg);
extern void EfxTransform_EvaluateFourPointPathSecondMatrix(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *resource; } S;

void EfxTransform_EvaluateSecondAttachmentMatrix(S *transform, s32 matrixOut)
{
    switch (transform->resource->mode) {
    case 0:
        EfxTransform_EvaluateAttachedPathSecondMatrix(transform, matrixOut);
        break;
    case 1:
        EfxTransform_EvaluateLinearPathSecondMatrix(transform, matrixOut);
        break;
    case 2:
        EfxTransform_EvaluateThreePointPathSecondMatrix(transform, matrixOut);
        break;
    case 3:
        EfxTransform_EvaluateFourPointPathSecondMatrix(transform, matrixOut);
        break;
    }
}
