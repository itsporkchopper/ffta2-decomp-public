#include "types.h"

typedef struct {
    u8 pad0[0x3000 + 0xdd0];
    s32 wdd0;
} MenuSpriteResourceQueueAccess;

extern MenuSpriteResourceQueueAccess *gMenuSpritesContext;

BOOL MenuSprites_IsResourceLoadQueueEmpty(void) {
    return gMenuSpritesContext->wdd0 == 0;
}
