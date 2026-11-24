#include "types.h"

extern void EfxTransform_EvaluateAttachedPathSecondPosition(void *self, s32 msg);
extern void EfxTransform_EvaluateLinearPathSecondPosition(void *self, s32 msg);
extern void EfxTransform_EvaluateThreePointPathSecondPosition(void *self, s32 msg);
extern void EfxTransform_EvaluateFourPointPathSecondPosition(void *self, s32 msg);

typedef struct { u8 pad[0x9e]; u8 mode; } M;
typedef struct { u8 pad[0xe0]; M *resource; } S;

void EfxTransform_EvaluateSecondAttachmentPosition(S *transform, s32 positionOut)
{
    switch (transform->resource->mode) {
    case 0:
        EfxTransform_EvaluateAttachedPathSecondPosition(transform, positionOut);
        break;
    case 1:
        EfxTransform_EvaluateLinearPathSecondPosition(transform, positionOut);
        break;
    case 2:
        EfxTransform_EvaluateThreePointPathSecondPosition(transform, positionOut);
        break;
    case 3:
        EfxTransform_EvaluateFourPointPathSecondPosition(transform, positionOut);
        break;
    }
}
