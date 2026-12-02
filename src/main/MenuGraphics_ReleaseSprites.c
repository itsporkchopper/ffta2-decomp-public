#include "menu_graphics_resource.h"
extern void *GraphicsHeap_ResolveVramAddress(u32 heapIndex, s32 byteOffset);
extern void Heap_FreeById(u32 heapIndex, s32 *address);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ResourceHeap_Free(u32 heapId, void *address);
extern void Mem_FreeThunk(u8 *ptr);
void MenuGraphics_ReleaseSprites(MenuGraphicsSpriteResource *spriteResource, s32 clearVram)
{
    u32 listIndex;
    u32 byteCount;
    void *textureAddress;
    if (spriteResource->textureOffset != -1) {
        if (clearVram != 0) {
            byteCount = spriteResource->textureByteCount;
            textureAddress = GraphicsHeap_ResolveVramAddress(10, spriteResource->textureOffset);
            MI_CpuFill8(textureAddress, 0, byteCount);
        }
        Heap_FreeById(10, &spriteResource->textureOffset);
    }
    if (spriteResource->lists != 0) {
        listIndex = 0;
        goto cond;
    body:
        if (spriteResource->lists[listIndex].sprites != 0) {
            ResourceHeap_Free(4, spriteResource->lists[listIndex].sprites);
        }
        listIndex++;
    cond:
        if (listIndex < spriteResource->listCount) goto body;
        ResourceHeap_Free(4, spriteResource->lists);
        spriteResource->lists = 0;
    }
    if (spriteResource->textureData != 0) {
        Mem_FreeThunk(spriteResource->textureData);
        spriteResource->textureData = 0;
    }
}
