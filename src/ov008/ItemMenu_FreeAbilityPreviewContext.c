#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} G;

extern G *gItemMenuAbilityPreviewContext;
extern void UiTexture_Release(u32 a);
extern void UiResource_FreeLoadedData(u32 a);
extern void Mem_Free(void *p);

void ItemMenu_FreeAbilityPreviewContext(void)
{
    G *g = gItemMenuAbilityPreviewContext;
    if (g == 0) {
        return;
    }
    UiTexture_Release(g->f4);
    UiTexture_Release(g->f8);
    UiResource_FreeLoadedData(g->f0);
    g->f0 = 0;
    Mem_Free(gItemMenuAbilityPreviewContext);
    gItemMenuAbilityPreviewContext = 0;
}
