#include "types.h"
extern u32 List_Remove(u32, u32);
void Battle_RemoveFirstActionCommand(u8 *self)
{
    u8 *p = *(u8 **)(self + 0xc92c);
    if (p == 0) return;
    p[0x1b] = 0;
    *(u32 *)(self + 0xc92c) = List_Remove(*(u32 *)(self + 0xc92c), *(u32 *)(self + 0xc92c));
}
