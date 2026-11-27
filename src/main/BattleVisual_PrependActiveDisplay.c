#include "types.h"
extern u32 List_Prepend(u32);
void BattleVisual_PrependActiveDisplay(u8 *p)
{
    *(u32 *)(p + 0x6ac) = List_Prepend(*(u32 *)(p + 0x6ac));
}
