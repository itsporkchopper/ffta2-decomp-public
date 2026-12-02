#include "types.h"
extern u32 List_Prepend(u32 head, u32 node);
void BattleVisual_PrependActiveDisplay(u8 *displayContext, u32 node)
{
    *(u32 *)(displayContext + 0x6ac) = List_Prepend(*(u32 *)(displayContext + 0x6ac), node);
}
