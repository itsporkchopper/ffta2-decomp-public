#include "types.h"
extern void SpriteAnim_SetFrame(u32);
void func_02063e1c(u8 *p)
{
    u8 *q = *(u8 **)(p + 0x74);
    if (q == 0) return;
    SpriteAnim_SetFrame(*(u32 *)(q + 0x10));
}
