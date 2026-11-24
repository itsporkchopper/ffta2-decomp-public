#include "types.h"
extern void SpriteAnim_SetFrame(u32);
void UnitActor_SetAnimationFrame(u8 *actor)
{
    u8 *animationEntry = *(u8 **)(actor + 0x74);
    if (animationEntry == 0) return;
    SpriteAnim_SetFrame(*(u32 *)(animationEntry + 0x10));
}
