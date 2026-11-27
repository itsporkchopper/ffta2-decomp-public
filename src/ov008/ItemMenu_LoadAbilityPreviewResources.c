#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} G;

typedef struct {
    u32 f0;
    u32 f4;
    u8 f8;
    u8 f9;
} L;

extern G *gItemMenuAbilityPreviewContext;
extern u8 gItemMenuAbilityPreviewDslNameStorage[];
extern u8 gItemMenuAbilityPreviewTextureKeyStorage[];
extern void UiDsl_InitLoadDescriptor(void *p);
extern u32 UiDsl_SubmitLoadDescriptor(void *p);
extern u32 JobLabel_GetOrCreateTextureCacheEntry(u32 a);
extern u32 ItemIcon_CreateTextureStrip(void *p, u32 a, u32 b);

void ItemMenu_LoadAbilityPreviewResources(void)
{
    L l;
    G *g = gItemMenuAbilityPreviewContext;
    if (g == 0) {
        return;
    }
    UiDsl_InitLoadDescriptor(&l);
    l.f4 = (u32)gItemMenuAbilityPreviewDslNameStorage;
    l.f8 = 2;
    l.f9 = 3;
    g->f0 = UiDsl_SubmitLoadDescriptor(&l);
    g->f4 = JobLabel_GetOrCreateTextureCacheEntry(3);
    g->f8 = ItemIcon_CreateTextureStrip(gItemMenuAbilityPreviewTextureKeyStorage, 1, 3);
}
