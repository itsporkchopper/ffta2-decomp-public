#include "types.h"
extern s32 UiResource_GetTextureNameEntry(u8 *, s32);
extern void *UiTexture_FindByName(s32);
void *UiResource_ResolveTexture(u8 *resource, s32 textureId) {
    if (textureId == 0xff) {
        return 0;
    }
    return UiTexture_FindByName(UiResource_GetTextureNameEntry(resource, textureId) + 1);
}
