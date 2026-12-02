#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern void UnitActor_RefreshAnimationPaletteOffset(void *actor);
extern u32 SpriteAnim_GetPaletteData(void *manager, SpriteAnimation *animation, u32 *paletteDataOut);

u32 UnitActor_GetSourcePalette(UnitActorManager *actorManager, UnitActor *actor, u32 *paletteDataOut)
{
    u32 paletteSizeBytes;
    UnitActor_RefreshAnimationPaletteOffset(actor);
    if (actor->animationEntry == 0) {
        paletteSizeBytes = 0;
    } else {
        paletteSizeBytes = SpriteAnim_GetPaletteData((void *)actorManager->spriteAnimManager, actor->animationEntry->animation, paletteDataOut);
    }
    if (paletteSizeBytes == 0) {
        *paletteDataOut = actor->sourcePalette;
        paletteSizeBytes = actor->paletteByteCount;
    }
    return paletteSizeBytes;
}
