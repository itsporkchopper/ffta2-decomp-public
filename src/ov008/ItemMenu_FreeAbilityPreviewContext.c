#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} G;

extern G *data_ov008_02139d10;
extern void UiTexture_Release(u32 a);
extern void UiResource_FreeLoadedData(u32 a);
extern void Mem_Free(void *p);

void ItemMenu_FreeAbilityPreviewContext(void)
{
    G *g = data_ov008_02139d10;
    if (g == 0) {
        return;
    }
    UiTexture_Release(g->f4);
    UiTexture_Release(g->f8);
    UiResource_FreeLoadedData(g->f0);
    g->f0 = 0;
    Mem_Free(data_ov008_02139d10);
    data_ov008_02139d10 = 0;
}
