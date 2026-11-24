#include "types.h"

extern void EfxTransform_EvaluateAttachedPathFirstMatrix(void *self, s32 msg);
extern void EfxTransform_EvaluateLinearPathFirstMatrix(void *self, s32 msg);
extern void EfxTransform_EvaluateThreePointPathFirstMatrix(void *self, s32 msg);
extern void EfxTransform_EvaluateFourPointPathFirstMatrix(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *resource; } S;

void EfxTransform_EvaluateFirstAttachmentMatrix(S *transform, s32 matrixOut)
{
    switch (transform->resource->mode) {
    case 0:
        EfxTransform_EvaluateAttachedPathFirstMatrix(transform, matrixOut);
        break;
    case 1:
        EfxTransform_EvaluateLinearPathFirstMatrix(transform, matrixOut);
        break;
    case 2:
        EfxTransform_EvaluateThreePointPathFirstMatrix(transform, matrixOut);
        break;
    case 3:
        EfxTransform_EvaluateFourPointPathFirstMatrix(transform, matrixOut);
        break;
    }
}
