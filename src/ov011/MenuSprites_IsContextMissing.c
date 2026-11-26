#include "types.h"

extern void *gMenuSpritesContext;

BOOL MenuSprites_IsContextMissing(void) {
    return gMenuSpritesContext == 0;
}
