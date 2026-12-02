#include "types.h"
typedef struct { u8 pad[0xc]; u16 flags; } UiTextureFlagsView;
extern s32 UiResource_GetTextureNameCount(u8 *);
extern s32 UiResource_GetTextureNameEntry(u8 *, s32);
extern UiTextureFlagsView *UiTexture_FindByName(s32);
extern void UiTexture_Release(UiTextureFlagsView *);
extern void Mem_Free(u8 *);
void UiResource_FreeLoadedData(u8 *resourceData) {
    s32 textureNames[20];
    s32 i;
    s32 textureCount;
    UiTextureFlagsView *texture;
    if (resourceData == 0) {
        return;
    }
    if (resourceData[2] == 0x80) {
        textureCount = UiResource_GetTextureNameCount(resourceData);
        i = 0;
        goto c1;
b1:
        textureNames[i] = UiResource_GetTextureNameEntry(resourceData, i) + 1;
        i++;
c1:
        if (i < textureCount) goto b1;
        i = 0;
        goto c2;
b2:
        texture = UiTexture_FindByName(textureNames[i]);
        if (texture != 0 && (texture->flags & 0x80) != 0) {
            UiTexture_Release(texture);
        }
        i++;
c2:
        if (i < textureCount) goto b2;
    }
    Mem_Free(resourceData);
}
