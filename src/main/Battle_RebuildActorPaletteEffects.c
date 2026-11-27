#include "types.h"
extern u8 *Battle_GetContext(void);
extern void UnitActorManager_RebuildPaletteEffects(u8 *a);

void Battle_RebuildActorPaletteEffects(void)
{
    UnitActorManager_RebuildPaletteEffects(Battle_GetContext() + 0x1b8 + 0x9c00);
}
