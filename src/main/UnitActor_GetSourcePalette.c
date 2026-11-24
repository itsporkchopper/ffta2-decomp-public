#include "types.h"

extern void UnitActor_RefreshAnimationPaletteOffset(void *o);
extern u32 SpriteAnim_GetPaletteData(void *a, void *b, u32 *c);

typedef struct {
    u8 pad[0x10];
    void *animation;
} Q;

typedef struct {
    u8 pad[0x74];
    Q *animationEntry;
    u8 pad2[0xe8 - 0x78];
    u32 sourcePalette;
    u16 paletteSizeBytes;
} O;

u32 UnitActor_GetSourcePalette(u8 *manager, O *actor, u32 *paletteDataOut)
{
    u32 paletteSizeBytes;
    UnitActor_RefreshAnimationPaletteOffset(actor);
    if (actor->animationEntry == 0) {
        paletteSizeBytes = 0;
    } else {
        paletteSizeBytes = SpriteAnim_GetPaletteData(*(void **)(manager + 0x25a4), actor->animationEntry->animation, paletteDataOut);
    }
    if (paletteSizeBytes == 0) {
        *paletteDataOut = actor->sourcePalette;
        paletteSizeBytes = actor->paletteSizeBytes;
    }
    return paletteSizeBytes;
}
