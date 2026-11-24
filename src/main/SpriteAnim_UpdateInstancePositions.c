#include "types.h"

typedef struct N { struct N *next; } N;
extern void SpriteInstance_UpdateProjectedPosition(void *a, void *b, s32 c);

void SpriteAnim_UpdateInstancePositions(u8 *a, s32 c)
{
    N *n = *(N **)(a + 0x150);
    goto cond;
body:
    SpriteInstance_UpdateProjectedPosition(a, n, c);
    n = n->next;
cond:
    if (n != 0) goto body;
}
