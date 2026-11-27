#include "types.h"

extern const u8 data_0211c378[];
extern void UiTexture_FindByName(const void *p);
extern void UiTexture_Release(void);

void Text_ReleaseInlineGraphicsTexture(void)
{
    UiTexture_FindByName(data_0211c378);
    UiTexture_Release();
}
