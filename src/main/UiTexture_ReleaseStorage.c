#include "types.h"
typedef struct { u8 f0[8]; u8 f8; u8 f9; } UiTextureLoadRequestAccess;
typedef struct { u8 pad[8]; void *fileBuffer; u16 fc; u16 storageSelector; u8 pad3[8]; UiTextureLoadRequestAccess *loadRequest; u8 f1c; u8 pad4[0x1f]; s32 e[16]; } UiTextureStorageAccess;
extern void UiTexture_ReleasePixelAddress(UiTextureStorageAccess *, u32);
extern void UiTexture_ReleasePaletteAddress(s32 *, u32);
extern void Mem_Free(void *);
void UiTexture_ReleaseStorage(UiTextureStorageAccess *texture) {
    s32 *paletteAddressSlot;
    s32 i;
    UiTextureLoadRequestAccess *loadRequest;
    if (texture == 0) {
        return;
    }
    loadRequest = texture->loadRequest;
    if (loadRequest != 0) {
        loadRequest->f9 = loadRequest->f8;
        loadRequest->f8 = 3;
        texture->loadRequest = 0;
    }
    paletteAddressSlot = texture->e;
    UiTexture_ReleasePixelAddress(texture, texture->storageSelector);
    i = 0;
    goto cond;
body:
    UiTexture_ReleasePaletteAddress(paletteAddressSlot, texture->storageSelector);
    i++;
    paletteAddressSlot += 2;
cond:
    if (i < 8) goto body;
    texture->fc = 0;
    texture->f1c = 0;
    if (texture->fileBuffer == 0) {
        return;
    }
    Mem_Free(texture->fileBuffer);
    texture->fileBuffer = 0;
}
