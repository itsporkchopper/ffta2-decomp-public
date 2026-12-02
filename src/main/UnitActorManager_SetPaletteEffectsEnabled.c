#include "types.h"
#include "unit_actor.h"
#pragma opt_common_subs off

extern void UnitActor_UpdatePaletteEffects(void *n, u32 tintStrength);

typedef struct {
    u8 f0 : 1;
    u8 paletteEffectsDisabled : 1;
    u8 f2 : 1;
    u8 fb : 1;
} S;

void UnitActorManager_SetPaletteEffectsEnabled(UnitActorManager *actorManager, s32 enabled)
{
    u32 x;
    UnitActor *n;
    u8 paletteEffectsDisabled = (enabled == 0);
    ((S *)&actorManager->unk_26ad)->paletteEffectsDisabled = paletteEffectsDisabled;
    if (((S *)&actorManager->unk_26ad)->paletteEffectsDisabled) {
        if (((S *)&actorManager->unk_26ad)->fb) {
            x = 0x1f;
        } else {
            x = 0;
        }
        x = (u8)x;
    } else {
        x = 0;
    }
    n = actorManager->activeActorHead;
    goto cond;
body:
    n->flags &= ~0x200;
    UnitActor_UpdatePaletteEffects(n, x);
    n = n->next;
cond:
    if (n != 0) goto body;
}
