#include "types.h"

extern void EfxTransform_EvaluateAttachedPathFirstPosition(void *self, s32 msg);
extern void EfxTransform_EvaluateLinearPathFirstPosition(void *self, s32 msg);
extern void EfxTransform_EvaluateThreePointPathFirstPosition(void *self, s32 msg);
extern void EfxTransform_EvaluateFourPointPathFirstPosition(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *resource; } S;

void EfxTransform_EvaluateFirstAttachmentPosition(S *transform, s32 positionOut)
{
    switch (transform->resource->mode) {
    case 0:
        EfxTransform_EvaluateAttachedPathFirstPosition(transform, positionOut);
        break;
    case 1:
        EfxTransform_EvaluateLinearPathFirstPosition(transform, positionOut);
        break;
    case 2:
        EfxTransform_EvaluateThreePointPathFirstPosition(transform, positionOut);
        break;
    case 3:
        EfxTransform_EvaluateFourPointPathFirstPosition(transform, positionOut);
        break;
    }
}
