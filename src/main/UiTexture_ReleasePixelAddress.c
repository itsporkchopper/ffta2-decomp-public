#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0x2a]; s32 pixelAddress; } UiTexturePixelReleaseAccess;
extern s32 UiTexture_GetPixelHeapId(u32);
extern void Heap_FreeById(s32, s32 *);
extern void UiTexture_ClearTrackedAddress(s32);
void UiTexture_ReleasePixelAddress(UiTexturePixelReleaseAccess *texture, u32 selector) {
    s32 heapId = UiTexture_GetPixelHeapId(selector);
    if (texture->pixelAddress == -1) {
        return;
    }
    if ((texture->fc & 0x100) == 0) {
        Heap_FreeById(heapId, &texture->pixelAddress);
    } else {
        UiTexture_ClearTrackedAddress(texture->pixelAddress);
    }
    texture->pixelAddress = -1;
}
