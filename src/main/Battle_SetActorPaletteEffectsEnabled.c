#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void UnitActorManager_SetPalettePulseSuppressed(void *actorManager, s32 suppressed);
extern void UnitActorManager_RebuildPaletteEffects(void *self);
extern void UnitActorManager_ClearNonDesaturationPaletteModes(void *actorManager);
extern void UnitActorManager_SetPaletteEffectsEnabled(void *actorManager, s32 enabled);
void Battle_SetActorPaletteEffectsEnabled(s32 enabled)
{
    UnitActorManager_SetPalettePulseSuppressed((u8 *)&Battle_GetContext()->actorManager, enabled == 0);
    if (enabled != 0) {
        UnitActorManager_RebuildPaletteEffects((u8 *)&Battle_GetContext()->actorManager);
    } else {
        UnitActorManager_ClearNonDesaturationPaletteModes((u8 *)&Battle_GetContext()->actorManager);
    }
    UnitActorManager_SetPaletteEffectsEnabled((u8 *)&Battle_GetContext()->actorManager, enabled);
}
