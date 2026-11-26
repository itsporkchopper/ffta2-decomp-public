#include "types.h"

extern u8 *gMenuSpritesContext;

void *MenuSprites_GetAnimationManager(void) {
    return gMenuSpritesContext + 0x1ec + 0x3c00;
}
