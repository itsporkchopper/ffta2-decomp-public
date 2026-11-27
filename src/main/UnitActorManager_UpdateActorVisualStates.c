#include "types.h"
#pragma opt_lifetimes off

extern u32 Timing_GetFrameCounter(void);
extern s32 List_Count(void *n);
extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_GetProperty(void *o, u32 k);
extern void UnitActor_ApplyPaletteTint(void *n, u32 x);
extern void UnitActor_UpdatePaletteEffects(void *n, s32 x);
extern u32 Unit_GetStateAnimationId(u32 o);
extern u32 Unit_GetBattleSlotProperty(u32 o, s32 k);
extern s32 UnitActor_SwitchAnimation(void *s, void *n, u32 c, u32 d, u32 e, u32 f, u32 g);
extern s32 Map_IsTexturePaletteReloadPending(void);
extern s32 UnitActor_IsBelowFlaggedTileSurface(void *n);
extern void UnitActor_GetTilePosition(void *n, u8 *a, u8 *b);
extern s32 func_02065d80(void *t);
extern void UnitActorManager_QueueFrameSequenceAtTile(u8 *s, u32 a, u32 b, u32 c, u32 d);
extern void UnitActor_UpdateSinglePieceDrawMode(void *n, u32 x);
extern void UnitActor_QueueCurrentAnimation(void *s, void *n);

typedef struct ActorVisualStateAccess {
    struct ActorVisualStateAccess *next;
    u32 f4;
    u32 f8;
    u32 unit;
    u8 pad[0xd2 - 0x10];
    u16 d2;
    u16 d4;
    u16 d6;
    u8 pad2[2];
    u16 actorFlags;
} ActorVisualStateAccess;

typedef struct {
    u8 pad[0x5a0];
    ActorVisualStateAccess *head;
    u8 pad2[0x6ac - 0x5a4];
    u8 mode;
    u8 f0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 pad3[2];
    u8 cnt;
} ActorManagerVisualStateAccess;

static inline BOOL bit1(void *actor)
{
    return (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 1) != 0;
}

static inline BOOL bit20(void *actor)
{
    return (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 0x20) != 0;
}

#define SS(o) ((ActorManagerVisualStateAccess *)((o) + 0x2000))

void UnitActorManager_UpdateActorVisualStates(u8 *self)
{
    u8 *r4;
    u32 q;
    ActorManagerVisualStateAccess *visualState;
    ActorVisualStateAccess *actor;
    s32 effectStrength;
    u32 frameCount;
    s32 actorIndex;
    s32 i;
    s32 paletteUpdateIndex;
    s32 v;
    u8 a;
    u8 b;
    u8 c;
    s32 nf2;
    u8 d;

    if (SS(self)->b2) {
        if (SS(self)->cnt != 0) {
            v = SS(self)->cnt - 1;
            if (v < 0) v = 0;
            SS(self)->cnt = v;
        }
    } else if (SS(self)->cnt < 0x1f) {
        v = SS(self)->cnt + 1;
        if (v > 0x1f) v = 0x1f;
        SS(self)->cnt = v;
    }
    nf2 = (SS(self)->b1 == 0);
    frameCount = Timing_GetFrameCounter();
    if (frameCount % 60 < 30) {
        *((u8 *)self + 0x26ad) &= ~8;
        effectStrength = 0;
    } else {
        *((u8 *)self + 0x26ad) |= 8;
        effectStrength = 0x1f;
    }
    q = Timing_GetFrameCounter();
    paletteUpdateIndex = q % List_Count(SS(self)->head);
    v = effectStrength * SS(self)->cnt;
    effectStrength = v / 31;
    if (effectStrength < 0) effectStrength = 0;
    if (effectStrength > 0x1f) effectStrength = 0x1f;
    visualState = SS(self);
    actor = visualState->head;
    actorIndex = 0;
    r4 = self + 0x228;
    goto cond;
body:
    {
        i = 0;
        if (nf2 != 0) {
            switch (visualState->mode) {
            case 2:
                if (!bit1(actor)) {
                    UnitActor_ApplyPaletteTint(actor, 0x7c00);
                    goto L4d0;
                }
            case 3:
                if (visualState->mode != 2) {
                    if (bit1(actor)) {
                        UnitActor_ApplyPaletteTint(actor, 0x1f);
                        goto L4d0;
                    }
                }
            case 4:
                if (bit20(actor)) goto L4d0;
                if (bit1(actor)) {
                    UnitActor_ApplyPaletteTint(actor, 0x1f);
                } else {
                    UnitActor_ApplyPaletteTint(actor, 0x7c00);
                }
                goto L4d0;
            default:
                if (paletteUpdateIndex == actorIndex || (actor->actorFlags & 0x2080) != 0) {
                    UnitActor_UpdatePaletteEffects(actor, effectStrength);
                }
            }
        }
    L4d0:
        if (actor->actorFlags & 1) {
            q = Unit_GetStateAnimationId(actor->unit);
            if (UnitActor_SwitchAnimation(self, actor, q, (u8)Unit_GetBattleSlotProperty(actor->unit, 0x30), 0, 0, 0) != 0) {
                actor->actorFlags &= ~1;
            }
        }
        if (Map_IsTexturePaletteReloadPending() == 0) {
            if (UnitActor_IsBelowFlaggedTileSurface(actor) != 0) {
                if (!(actor->actorFlags & 4)) {
                    actor->actorFlags |= 4;
                    UnitActor_GetTilePosition(actor, &a, &b);
                    UnitActorManager_QueueFrameSequenceAtTile(self + 0x228 + 0x2400, a, b, func_02065d80(UnitActor_GetUnit(actor)) != 0, 1);
                    actor->d2 = 0;
                    actor->d4 = 0;
                    actor->d6 = 0;
                    i = 1;
                }
            } else if (actor->actorFlags & 4) {
                actor->actorFlags &= ~4;
                UnitActor_GetTilePosition(actor, &c, &d);
                UnitActorManager_QueueFrameSequenceAtTile(self + 0x228 + 0x2400, c, d, func_02065d80(UnitActor_GetUnit(actor)) != 0, 0);
                actor->d2 = 0;
                actor->d4 = 0;
                actor->d6 = 0;
                i = 1;
            }
            if (actor->actorFlags & 4) {
                UnitActor_UpdateSinglePieceDrawMode(actor, 1);
            } else {
                UnitActor_UpdateSinglePieceDrawMode(actor, 0);
            }
        }
        if (i != 0 && (actor->actorFlags & 0x100)) {
            UnitActor_QueueCurrentAnimation(self, actor);
        }
    }
    actor = actor->next;
    actorIndex = (s32)((u32)actorIndex + 1u);
cond:
    if (actor != 0) goto body;
    if (SS(self)->mode != 2 && SS(self)->mode != 3 && SS(self)->mode != 4) goto done;
    SS(self)->mode = 0;
done:
    return;
}
