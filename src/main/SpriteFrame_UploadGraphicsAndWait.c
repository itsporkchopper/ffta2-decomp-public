#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } TaskView;
extern u32 SpriteFrame_QueueTextureUpload(u32 resource, u32 textureAddress);
extern u32 SpriteFrame_QueuePaletteUpload(u32 resource, u32 paletteAddress);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32 sourceBuffer, u32 destination);
void SpriteFrame_UploadGraphicsAndWait(u32 resource, u32 textureAddress, u32 paletteAddress, TaskView *task)
{
    u32 textureData, paletteData;
    goto c1;
b1:
    task->yieldCallback(1);
c1:
    textureData = SpriteFrame_QueueTextureUpload(resource, textureAddress);
    if (textureData == 0) goto b1;
    goto c2;
b2:
    task->yieldCallback(1);
c2:
    paletteData = SpriteFrame_QueuePaletteUpload(resource, paletteAddress);
    if (paletteData == 0) goto b2;
    do {
        task->yieldCallback(1);
    } while (GraphicsTransferQueue_ContainsTransfer(textureData, textureAddress) != 0 || GraphicsTransferQueue_ContainsTransfer(paletteData, paletteAddress) != 0);
}
