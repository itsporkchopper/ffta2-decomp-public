#include "types.h"

typedef struct {
    u8 pad0[8];
    u8 *w8;
} Self;

extern void SpriteResource_PurgeUnusedGraphics(void *);
extern void SpriteResource_UpdateLoads(void *);
extern void SpriteAnim_UpdateAll(void *);

void MenuSprites_UpdateTask(Self *self) {
    u8 *p = self->w8;
    SpriteResource_PurgeUnusedGraphics(p);
    SpriteResource_UpdateLoads(p);
    SpriteAnim_UpdateAll(p + 0x1ec + 0x3c00);
}
