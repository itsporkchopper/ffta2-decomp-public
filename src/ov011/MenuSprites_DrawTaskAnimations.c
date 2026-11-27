#include "types.h"

typedef struct {
    u8 pad0[8];
    u8 *w8;
} Self;

extern void Graphics_SetMapRelativeViewMatrix(s32, s32, s32, s32);
extern void SpriteAnim_DrawAll(void *);

void MenuSprites_DrawTaskAnimations(Self *self) {
    u8 *p = self->w8;
    Graphics_SetMapRelativeViewMatrix(0, 0, 0, 0);
    SpriteAnim_DrawAll(p + 0x1ec + 0x3c00);
}
