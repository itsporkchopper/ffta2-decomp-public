#include "types.h"

typedef struct {
    u8 pad0[0x78];
    u32 w78;
    u32 w7c;
    u32 w80;
    u32 w84;
} Self;

typedef struct {
    u32 a;
    u32 b;
    u8 c;
    u8 d;
} S;

extern u8 gMenuSpritesDslName[];
extern u8 gMenuItemIconTextureCacheName[];
extern u8 gMenuSpritesSupplementalDslName[];
extern void UiDsl_InitLoadDescriptor(void *);
extern u32 UiDsl_SubmitLoadDescriptor(void *);
extern u32 ItemIcon_CreateTextureStrip(void *, s32, s32);
extern u32 JobLabel_GetOrCreateTextureCacheEntry(s32);
extern s32 PartyMenu_GetEntryMode(void);

void PartyMenu_BeginUiResourceLoads(Self *self) {
    S s;
    UiDsl_InitLoadDescriptor(&s);
    s.b = (u32)gMenuSpritesDslName;
    s.c = 2;
    s.d = 3;
    self->w78 = UiDsl_SubmitLoadDescriptor(&s);
    self->w80 = ItemIcon_CreateTextureStrip(gMenuItemIconTextureCacheName, 8, 3);
    self->w84 = JobLabel_GetOrCreateTextureCacheEntry(3);
    if (PartyMenu_GetEntryMode() == 0 || PartyMenu_GetEntryMode() == 4 || PartyMenu_GetEntryMode() == 7) {
        s.b = (u32)gMenuSpritesSupplementalDslName;
        s.c = 2;
        s.d = 3;
        self->w7c = UiDsl_SubmitLoadDescriptor(&s);
    }
}
