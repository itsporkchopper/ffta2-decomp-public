#include "types.h"
extern u8 *Battle_GetContext(void);
extern void UnitActorManager_RebuildPaletteEffects(u8 *a);

void func_0206e2d8(void)
{
    UnitActorManager_RebuildPaletteEffects(Battle_GetContext() + 0x1b8 + 0x9c00);
}
