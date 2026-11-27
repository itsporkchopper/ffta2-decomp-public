#include "types.h"
extern u32 gUiTextureLocalizedResourceNames[];
extern s32 strcmp(u32, u32);
u32 UiTexture_UsesLocalizedPath(u32 textureName) {
    s32 i;
    if (textureName == 0) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    if (strcmp(gUiTextureLocalizedResourceNames[i], textureName) == 0) {
        return 1;
    }
    i++;
cond:
    if (i < 0x14) goto body;
    return 0;
}
