#include "types.h"
typedef struct { u16 textureOffsetBlocks16, textureSizeBlocks16, paletteOffsetBlocks16, paletteSizeBlocks16; } SpriteFrameResource;
extern s32 TransferQueue_Push(u32, u32, void *, u32);
void *SpriteFrame_QueuePaletteUpload(SpriteFrameResource *resource, u32 paletteAddress)
{
    void *paletteData;
    if (resource->paletteOffsetBlocks16 == 0) return 0;
    paletteData = (u8 *)resource + resource->paletteOffsetBlocks16 * 16;
    if (TransferQueue_Push(1, paletteAddress, paletteData, resource->paletteSizeBlocks16 * 16) == 0) paletteData = 0;
    return paletteData;
}
