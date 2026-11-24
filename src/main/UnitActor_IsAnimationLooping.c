#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *animation; } N;
typedef struct { u8 pad[0x74]; N *animationEntry; u8 pad2[0x60]; u16 fda; } O;

extern u32 SpriteAnim_IsLooping(I *);

u32 UnitActor_IsAnimationLooping(O *actor)
{
    if (actor->animationEntry == 0) return 0;
    return SpriteAnim_IsLooping(actor->animationEntry->animation);
}
