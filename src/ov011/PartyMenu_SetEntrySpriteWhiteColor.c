#include "types.h"

typedef struct {
    void *p0;
    u8 pad4[0x58 - 4];
    void *p58;
} Self;

extern u32 Unit_GetProperty(void *, s32);
extern void SpriteInstance_SetColor(void *, u32);

static inline BOOL fl(void *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}

void PartyMenu_SetEntrySpriteWhiteColor(Self *self) {
    if (self->p58 == 0) return;
    if (fl(self->p0, 0x200)) return;
    SpriteInstance_SetColor((u8 *)self + 4, 0x7fff);
}
