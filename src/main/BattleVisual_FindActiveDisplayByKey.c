#include "types.h"
extern void *func_020ee990(void *, u32);
void *BattleVisual_FindActiveDisplayByKey(u8 *p, u32 k)
{
    return func_020ee990(*(void **)(p + 0x6ac), k);
}
