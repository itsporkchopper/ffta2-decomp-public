#include "types.h"

extern void *List_Append(void *p);

void SpriteAnim_AttachInstance(u8 *a)
{
    *(void **)(a + 0x150) = List_Append(*(void **)(a + 0x150));
}
