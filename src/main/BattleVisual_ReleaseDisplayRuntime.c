#include "types.h"
extern u8 *Battle_GetContext(void);
extern void BattleVisual_ReleaseDisplayResources(u8 *a);
extern void Mem_Free(u8 *a);

void BattleVisual_ReleaseDisplayRuntime(void)
{
    if (*(u8 **)(Battle_GetContext() + 0xc000 + 0x924) == 0) return;
    BattleVisual_ReleaseDisplayResources(*(u8 **)(Battle_GetContext() + 0xc000 + 0x924));
    Mem_Free(*(u8 **)(Battle_GetContext() + 0xc000 + 0x924));
    *(u8 **)(Battle_GetContext() + 0xc000 + 0x924) = 0;
}
