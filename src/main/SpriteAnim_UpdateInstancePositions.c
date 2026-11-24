#include "types.h"

typedef struct N { struct N *next; } N;
extern void SpriteInstance_UpdateProjectedPosition(void *a, void *b, s32 c);

void SpriteAnim_UpdateInstancePositions(u8 *animation, s32 c)
{
    N *instance = *(N **)(animation + 0x150);
    goto cond;
body:
    SpriteInstance_UpdateProjectedPosition(animation, instance, c);
    instance = instance->next;
cond:
    if (instance != 0) goto body;
}
