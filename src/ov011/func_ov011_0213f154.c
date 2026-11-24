#include "types.h"

typedef struct {
    u8 pad0[0x78];
    void *w78;
    void *w7c;
    void *w80;
    void *w84;
} Self;

extern void UiTexture_Release(void *);
extern void func_020a3924(void *);

void func_ov011_0213f154(Self *self) {
    UiTexture_Release(self->w80);
    UiTexture_Release(self->w84);
    func_020a3924(self->w78);
    self->w78 = 0;
    func_020a3924(self->w7c);
    self->w7c = 0;
}
