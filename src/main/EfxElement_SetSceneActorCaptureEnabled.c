#include "types.h"
extern struct { s32 a, b; } gEfxElementSceneOffsetAndCaptureControl;
void EfxElement_SetSceneActorCaptureEnabled(s32 sceneActorCaptureEnabled)
{
    gEfxElementSceneOffsetAndCaptureControl.b = sceneActorCaptureEnabled;
}
