#include "types.h"

typedef struct ActorPaletteAccess {
    u8 pad[0xe4];
    void *paletteBuffer;
    u8 pade8[4];
    u16 paletteByteCount;
} ActorPaletteAccess;

extern s32 UnitActor_ArePaletteUpdatesEnabled(ActorPaletteAccess *);
extern void UnitActor_BindPaletteOverride(ActorPaletteAccess *);
extern void *UnitActor_GetUnit(ActorPaletteAccess *);
extern void BattleEffect_RequestActorPaletteRefresh(void *, void *, u32);

void UnitActor_UpdatePaletteOverride(ActorPaletteAccess *actor)
{
    if (UnitActor_ArePaletteUpdatesEnabled(actor) != 0) {
        UnitActor_BindPaletteOverride(actor);
    } else {
        BattleEffect_RequestActorPaletteRefresh(UnitActor_GetUnit(actor), actor->paletteBuffer, actor->paletteByteCount);
    }
}
