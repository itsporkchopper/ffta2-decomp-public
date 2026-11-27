#include "types.h"
extern void SpriteFrame_UploadTextureAndWait(void *a, void *b, void *c);
void SpriteFrame_QueueTextureUploadAndWait(void *a, void *b, void *c)
{
    SpriteFrame_UploadTextureAndWait(a, b, c);
}
