#include "menu_graphics_resource.h"
extern s32 Heap_AllocById(u32 heapIndex, u32 sizeBytes);
extern void TransferQueue_Push(u32 transferKind, s32 destination, u8 *sourceBuffer, u32 byteCount);
void MenuGraphics_QueueSubObjTextures(MenuGraphicsSpriteResource *spriteResource)
{
    if (spriteResource->textureOffset != -1) {
        return;
    }
    spriteResource->textureOffset = Heap_AllocById(10, spriteResource->textureByteCount);
    TransferQueue_Push(0x23, spriteResource->textureOffset, spriteResource->textureData, spriteResource->textureByteCount);
}
