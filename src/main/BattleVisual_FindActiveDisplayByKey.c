#include "types.h"
extern void *BattleVisual_FindActiveDisplayNodeByKey(void *, u32);
void *BattleVisual_FindActiveDisplayByKey(u8 *displayContext, u32 displayKey)
{
    return BattleVisual_FindActiveDisplayNodeByKey(*(void **)(displayContext + 0x6ac), displayKey);
}
