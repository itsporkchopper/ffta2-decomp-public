#include "types.h"
extern void *BattleVisual_FindActiveDisplayNodeByKey(void *, u32);
void *BattleVisual_FindActiveDisplayByKey(u8 *p, u32 k)
{
    return BattleVisual_FindActiveDisplayNodeByKey(*(void **)(p + 0x6ac), k);
}
