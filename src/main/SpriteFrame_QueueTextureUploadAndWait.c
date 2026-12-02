#include "types.h"
extern void SpriteFrame_UploadTextureAndWait(void *resource, void *textureAddress, void *task);
void SpriteFrame_QueueTextureUploadAndWait(void *resource, void *textureAddress, void *task)
{
    SpriteFrame_UploadTextureAndWait(resource, textureAddress, task);
}
