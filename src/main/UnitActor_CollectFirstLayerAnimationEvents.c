#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *p10; } N;
typedef struct { u8 pad[0x74]; N *f74; u8 pad2[0x60]; u16 fda; } O;

extern u32 SpriteAnim_CollectFirstLayerEvents(u32, I *);

u32 UnitActor_CollectFirstLayerAnimationEvents(u32 a, O *o)
{
    if (o->f74 == 0) return 0;
    return SpriteAnim_CollectFirstLayerEvents(a, o->f74->p10);
}
