#include "types.h"
extern void *BattleVisual_FindActiveDisplayNodeByKey(void *, u32);
void *BattleVisual_FindNextActiveDisplayByKey(u8 *p)
{
    return BattleVisual_FindActiveDisplayNodeByKey(*(void **)p, p[0x30]);
}
