#include "types.h"

typedef struct SpriteAnimPositionListNodeView { struct SpriteAnimPositionListNodeView *next; } SpriteAnimPositionListNodeView;
extern void SpriteInstance_UpdateProjectedPosition(void *animation, void *instance, s32 c);

void SpriteAnim_UpdateInstancePositions(u8 *animation, s32 c)
{
    SpriteAnimPositionListNodeView *instance = *(SpriteAnimPositionListNodeView **)(animation + 0x150);
    goto cond;
body:
    SpriteInstance_UpdateProjectedPosition(animation, instance, c);
    instance = instance->next;
cond:
    if (instance != 0) goto body;
}
