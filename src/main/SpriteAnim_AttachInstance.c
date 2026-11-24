#include "types.h"

extern void *List_Append(void *p);

void SpriteAnim_AttachInstance(u8 *animation)
{
    *(void **)(animation + 0x150) = List_Append(*(void **)(animation + 0x150));
}
