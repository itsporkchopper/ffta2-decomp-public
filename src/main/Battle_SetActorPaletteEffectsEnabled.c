#include "types.h"
extern u8 *Battle_GetContext(void);
extern void UnitActorManager_SetPalettePulseSuppressed(void *p, s32 a);
extern void UnitActorManager_RebuildPaletteEffects(void *p);
extern void UnitActorManager_ClearNonDesaturationPaletteModes(void *p);
extern void UnitActorManager_SetPaletteEffectsEnabled(void *p, s32 a);
void Battle_SetActorPaletteEffectsEnabled(s32 a)
{
    UnitActorManager_SetPalettePulseSuppressed(Battle_GetContext() + 0x9db8, a == 0);
    if (a != 0) {
        UnitActorManager_RebuildPaletteEffects(Battle_GetContext() + 0x9db8);
    } else {
        UnitActorManager_ClearNonDesaturationPaletteModes(Battle_GetContext() + 0x9db8);
    }
    UnitActorManager_SetPaletteEffectsEnabled(Battle_GetContext() + 0x9db8, a);
}
