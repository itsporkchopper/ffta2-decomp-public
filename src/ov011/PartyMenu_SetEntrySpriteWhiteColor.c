#include "types.h"

typedef struct {
    void *unit;
    u8 pad4[0x58 - 4];
    void *animation;
} MenuSpriteWhiteColorEntryAccess;

extern u32 Unit_GetProperty(void *, s32);
extern void SpriteInstance_SetColor(void *, u32);

static inline BOOL fl(void *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

void PartyMenu_SetEntrySpriteWhiteColor(MenuSpriteWhiteColorEntryAccess *self) {
    if (self->animation == 0) return;
    if (fl(self->unit, 0x200)) return;
    SpriteInstance_SetColor((u8 *)self + 4, 0x7fff);
}
