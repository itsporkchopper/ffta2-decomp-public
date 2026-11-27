#include "types.h"
typedef struct { u8 b0; u8 b1; u8 f0 : 1; u8 f1 : 1; } F;
typedef struct { u32 a, b, c, d, e; } G;
extern F gEfxScenePaletteTransitionControlStorage;
extern G gBattleEffectActorPaletteRefreshRequestStorage;
extern u8 *Battle_GetContext(void);
extern void UnitActorManager_SetPaletteUpdatesEnabled(u8 *, s32);
extern u32 UnitActor_FindByUnit(u8 *, u32);
void BattleEffect_RequestActorPaletteRefresh(u32 a, u32 b, u32 c)
{
    u8 *p = Battle_GetContext();
    if (gEfxScenePaletteTransitionControlStorage.f0 == 1) {
        UnitActorManager_SetPaletteUpdatesEnabled(Battle_GetContext() + 0x1b8 + 0x9c00, 1);
        gEfxScenePaletteTransitionControlStorage.f1 = 0;
        return;
    }
    gBattleEffectActorPaletteRefreshRequestStorage.a = 1;
    gBattleEffectActorPaletteRefreshRequestStorage.b = a;
    gBattleEffectActorPaletteRefreshRequestStorage.c = UnitActor_FindByUnit(p + 0x1b8 + 0x9c00, a);
    gBattleEffectActorPaletteRefreshRequestStorage.d = b;
    gBattleEffectActorPaletteRefreshRequestStorage.e = c;
}
