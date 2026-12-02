#include "types.h"
extern void *BattleVisual_FindActiveDisplayNodeByKey(void *, u32);
void *BattleVisual_FindNextActiveDisplayByKey(u8 *activeDisplay)
{
    return BattleVisual_FindActiveDisplayNodeByKey(*(void **)activeDisplay, activeDisplay[0x30]);
}
