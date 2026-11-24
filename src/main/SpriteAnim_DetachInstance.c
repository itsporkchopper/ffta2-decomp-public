#include "types.h"

extern void *List_Remove(void *p);

void SpriteAnim_DetachInstance(u8 *a)
{
    *(void **)(a + 0x150) = List_Remove(*(void **)(a + 0x150));
}
