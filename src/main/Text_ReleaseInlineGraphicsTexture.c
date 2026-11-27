#include "types.h"

extern const u8 gTextInlineGraphicsReleaseTextureName[];
extern void UiTexture_FindByName(const void *p);
extern void UiTexture_Release(void);

void Text_ReleaseInlineGraphicsTexture(void)
{
    UiTexture_FindByName(gTextInlineGraphicsReleaseTextureName);
    UiTexture_Release();
}
