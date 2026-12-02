#include "party_menu.h"

typedef struct {
    u32 a;
    u32 dslNameAddress;
    u8 c;
    u8 d;
} UiDslLoadDescriptorView;

extern char gMenuSpritesDslName[];
extern u8 gMenuItemIconTextureCacheName[];
extern u8 gMenuSpritesSupplementalDslName[];
extern void UiDsl_InitLoadDescriptor(void *);
extern u32 UiDsl_SubmitLoadDescriptor(void *);
extern u32 ItemIcon_CreateTextureStrip(void *, s32, s32);
extern u32 JobLabel_GetOrCreateTextureCacheEntry(s32);
extern s32 PartyMenu_GetEntryMode(void);

void PartyMenu_BeginUiResourceLoads(PartyMenuContext *self) {
    UiDslLoadDescriptorView loadDescriptor;
    UiDsl_InitLoadDescriptor(&loadDescriptor);
    loadDescriptor.dslNameAddress = (u32)gMenuSpritesDslName;
    loadDescriptor.c = 2;
    loadDescriptor.d = 3;
    self->listLayoutResourceAddress = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
    self->itemIconTextureStrip = ItemIcon_CreateTextureStrip(gMenuItemIconTextureCacheName, 8, 3);
    self->jobLabelTextureCacheEntry = JobLabel_GetOrCreateTextureCacheEntry(3);
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4 || PartyMenu_GetEntryMode() == 7) {
        loadDescriptor.dslNameAddress = (u32)gMenuSpritesSupplementalDslName;
        loadDescriptor.c = 2;
        loadDescriptor.d = 3;
        self->bankedLayoutResourceAddress = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
    }
}

// linker-alias: gMenuItemIconTextureCacheName gMenuSpritesDslName 0x8 .data
// linker-alias: gMenuSpritesSupplementalDslName gMenuSpritesDslName 0x18 .data
char gMenuSpritesDslName[36] =
    "hensei\0\0"
    "hensei_icons\0\0\0\0"
    "hensei_item";
