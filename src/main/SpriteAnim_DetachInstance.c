#include "types.h"

extern void *List_Remove(void *listHead);

void SpriteAnim_DetachInstance(u8 *animation)
{
    *(void **)(animation + 0x150) = List_Remove(*(void **)(animation + 0x150));
}
