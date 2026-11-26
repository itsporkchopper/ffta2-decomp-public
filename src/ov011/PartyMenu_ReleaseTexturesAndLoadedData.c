#include "types.h"

typedef struct {
    u8 pad0[0x78];
    void *w78;
    void *w7c;
    void *w80;
    void *w84;
} Self;

extern void UiTexture_Release(void *);
extern void UiResource_FreeLoadedData(void *);

void PartyMenu_ReleaseTexturesAndLoadedData(Self *self) {
    UiTexture_Release(self->w80);
    UiTexture_Release(self->w84);
    UiResource_FreeLoadedData(self->w78);
    self->w78 = 0;
    UiResource_FreeLoadedData(self->w7c);
    self->w7c = 0;
}
