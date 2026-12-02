#include "party_menu.h"

extern void UiTexture_Release(void *);
extern void UiResource_FreeLoadedData(void *);

void PartyMenu_ReleaseTexturesAndLoadedData(PartyMenuContext *self) {
    UiTexture_Release((void *)self->itemIconTextureStrip);
    UiTexture_Release((void *)self->jobLabelTextureCacheEntry);
    UiResource_FreeLoadedData((void *)self->listLayoutResourceAddress);
    self->listLayoutResourceAddress = 0;
    UiResource_FreeLoadedData((void *)self->bankedLayoutResourceAddress);
    self->bankedLayoutResourceAddress = 0;
}
