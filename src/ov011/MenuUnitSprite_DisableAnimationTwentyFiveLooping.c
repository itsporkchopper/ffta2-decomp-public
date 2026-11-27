#include "types.h"

typedef struct {
    u8 pad0[0x144];
    u32 w144;
} Obj;

typedef struct {
    u8 pad0[0x58];
    Obj *p58;
    u8 pad5c[0x6c - 0x5c];
    u16 h6c;
} Self;

void MenuUnitSprite_DisableAnimationTwentyFiveLooping(Self *self) {
    if (self->p58 == 0) return;
    if (self->h6c != 0x19) return;
    self->p58->w144 &= ~0x400;
    self->h6c = 0;
}
