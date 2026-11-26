#include "types.h"

extern void *gMenuSpritesContext;

BOOL MenuSprites_HasContext(void) {
    return gMenuSpritesContext != 0;
}
