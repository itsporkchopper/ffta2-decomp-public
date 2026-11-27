#include "types.h"

extern u8 gUiTextureWindowTitleLookupNameStorage[];
extern s32 UiTexture_FindByName(void *);

s32 UiTexture_FindWindowTitle(void)
{
    return UiTexture_FindByName(gUiTextureWindowTitleLookupNameStorage);
}
