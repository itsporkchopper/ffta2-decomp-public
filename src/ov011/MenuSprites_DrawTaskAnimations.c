#include "types.h"

typedef struct {
    u8 pad0[8];
    u8 *w8;
} Self;

extern void func_ov000_01ffd06c(s32, s32, s32, s32);
extern void SpriteAnim_DrawAll(void *);

void MenuSprites_DrawTaskAnimations(Self *self) {
    u8 *p = self->w8;
    func_ov000_01ffd06c(0, 0, 0, 0);
    SpriteAnim_DrawAll(p + 0x1ec + 0x3c00);
}
