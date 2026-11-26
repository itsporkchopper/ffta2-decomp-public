#include "types.h"

extern void SpriteInstance_SetAlpha(void *);

void PartyMenu_SetEntrySpriteAlpha(u8 *self) {
    SpriteInstance_SetAlpha(self + 4);
}
