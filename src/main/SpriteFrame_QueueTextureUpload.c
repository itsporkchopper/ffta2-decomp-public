#include "types.h"
typedef struct { u16 textureOffsetBlocks16, textureSizeBlocks16; } H;
extern s32 TransferQueue_Push(u32, u32, void *, u32);
void *SpriteFrame_QueueTextureUpload(H *resource, u32 textureAddress)
{
    void *textureData;
    if (resource->textureOffsetBlocks16 == 0) return 0;
    textureData = (u8 *)resource + resource->textureOffsetBlocks16 * 16;
    if (TransferQueue_Push(0, textureAddress, textureData, resource->textureSizeBlocks16 * 16) == 0) textureData = 0;
    return textureData;
}
