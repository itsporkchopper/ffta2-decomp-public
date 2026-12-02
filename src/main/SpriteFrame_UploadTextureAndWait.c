#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } TaskView;
extern u32 SpriteFrame_QueueTextureUpload(u32 resource, u32 textureAddress);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32 sourceBuffer, u32 destination);
void SpriteFrame_UploadTextureAndWait(u32 resource, u32 textureAddress, TaskView *task)
{
    u32 textureData;
    goto c1;
b1:
    task->yieldCallback(1);
c1:
    textureData = SpriteFrame_QueueTextureUpload(resource, textureAddress);
    if (textureData == 0) goto b1;
    do {
        task->yieldCallback(1);
    } while (GraphicsTransferQueue_ContainsTransfer(textureData, textureAddress) != 0);
}
