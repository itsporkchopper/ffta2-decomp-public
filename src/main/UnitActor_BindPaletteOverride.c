#include "types.h"

extern void SpriteAnim_InvalidatePaletteUploads(void *a);

typedef struct {
    u8 pad[0x14c];
    u32 paletteOverride;
} R;

typedef struct {
    u8 pad[0x10];
    R *animation;
} Q;

typedef struct {
    u8 pad[0x74];
    Q *animationEntry;
    u8 pad2[0xda - 0x78];
    u16 da;
    u8 pad3[0xe4 - 0xdc];
    u32 paletteBuffer;
} O;

u32 UnitActor_BindPaletteOverride(O *actor)
{
    if (actor->animationEntry == 0) return 0;
    actor->animationEntry->animation->paletteOverride = actor->paletteBuffer;
    actor->da |= 0x2000;
    SpriteAnim_InvalidatePaletteUploads(actor->animationEntry->animation);
    return 1;
}
