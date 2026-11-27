#include "types.h"
extern struct { s32 a, b; } gEfxElementSceneOffsetAndCaptureControl;
void EfxElement_SetSceneActorCaptureEnabled(s32 v)
{
    gEfxElementSceneOffsetAndCaptureControl.b = v;
}
