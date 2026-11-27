#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *sprites; } E;
typedef struct { u32 f0; u8 *f4; u32 listCount; E *lists; u32 f10, textureByteCount; u8 *textureData; s32 textureOffset; u32 f20; u32 f24; } O;
extern void *GraphicsHeap_ResolveVramAddress(u32 a, s32 b);
extern void Heap_FreeById(u32 a, s32 *p);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ResourceHeap_Free(u32 a, void *p);
extern void Mem_FreeThunk(u8 *p);
void MenuGraphics_ReleaseSprites(O *spriteResource, s32 clearVram)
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
