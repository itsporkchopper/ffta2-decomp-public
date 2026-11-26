#include "types.h"

typedef struct {
    u8 pad0[0x3000 + 0xdd0];
    s32 wdd0;
} Big;

extern Big *gMenuSpritesContext;

BOOL func_ov011_02143b74(void) {
    return gMenuSpritesContext->wdd0 == 0;
}
