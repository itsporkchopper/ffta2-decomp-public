#include "event_message_task.h"
#include "types.h"
void EventScript_EnsureChoiceFaceTexture(u32 faceTextureId, u32 flipX)
{
    UiTextureCacheEntry *faceTexture;
    if (gEventMessageTaskState.choiceFaceTexture != 0) return;
    faceTexture = UiTexture_RequestFaceById(faceTextureId, 0);
    gEventMessageTaskState.choiceFaceTexture = faceTexture;
    if (faceTexture != 0 && flipX != 0) faceTexture->flags |= 0x8000;
}
