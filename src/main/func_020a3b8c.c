#include "types.h"
extern s32 UiResource_GetTextureNameEntry(u8 *, s32);
extern void *UiTexture_FindByName(s32);
void *func_020a3b8c(u8 *o, s32 k) {
    if (k == 0xff) {
        return 0;
    }
    return UiTexture_FindByName(UiResource_GetTextureNameEntry(o, k) + 1);
}
