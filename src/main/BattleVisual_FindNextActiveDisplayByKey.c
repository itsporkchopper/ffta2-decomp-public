#include "types.h"
extern void *func_020ee990(void *, u32);
void *BattleVisual_FindNextActiveDisplayByKey(u8 *p)
{
    return func_020ee990(*(void **)p, p[0x30]);
}
