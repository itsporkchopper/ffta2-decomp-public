#include "menu_graphics_resource.h"
extern s32 Heap_AllocById(u32 heapIndex, u32 sizeBytes);
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadOBJ(u8 *source, s32 b, u32 c);
extern void Mem_FreeThunk(u8 *ptr);
void MenuGraphics_UploadSubObjTextures(MenuGraphicsSpriteResource *spriteResource)
{
    if (spriteResource->textureOffset != -1) {
        return;
    }
    spriteResource->textureOffset = Heap_AllocById(10, spriteResource->textureByteCount);
    DC_FlushRange(spriteResource->textureData, spriteResource->textureByteCount);
    GXS_LoadOBJ(spriteResource->textureData, spriteResource->textureOffset, spriteResource->textureByteCount);
    if (spriteResource->flags & 1) {
        return;
    }
    Mem_FreeThunk(spriteResource->textureData);
    spriteResource->textureData = 0;
}
