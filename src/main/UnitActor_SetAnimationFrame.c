#include "types.h"
extern void SpriteAnim_SetFrame(u32);
void UnitActor_SetAnimationFrame(u8 *p)
{
    u8 *q = *(u8 **)(p + 0x74);
    if (q == 0) return;
    SpriteAnim_SetFrame(*(u32 *)(q + 0x10));
}
