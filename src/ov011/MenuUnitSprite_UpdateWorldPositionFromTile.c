#include "types.h"

typedef struct {
    u8 pad0[4];
    u8 b4[0x6e - 4];
    u8 b6e;
    u8 b6f;
} Self;

extern s32 Map_GetTileHeight(u32, u32);
extern void SpriteInstance_SetWorldPosition(void *, s32, s32, s32);

#pragma opt_propagation off
void MenuUnitSprite_UpdateWorldPositionFromTile(Self *self) {
    u32 a = self->b6e;
    u32 b = self->b6f;
    s16 x = a * 32 + 16;
    s16 y = b * 32 + 16;
    s16 z = (s16)(Map_GetTileHeight(a, b) << 4);
    SpriteInstance_SetWorldPosition(self->b4, x, z, y);
}
