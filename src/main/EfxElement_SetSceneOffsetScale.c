#include "types.h"
extern struct { s32 a, b; } gEfxElementSceneOffsetAndCaptureControl;
void EfxElement_SetSceneOffsetScale(s32 sceneOffsetScale)
{
    gEfxElementSceneOffsetAndCaptureControl.a = sceneOffsetScale;
}
