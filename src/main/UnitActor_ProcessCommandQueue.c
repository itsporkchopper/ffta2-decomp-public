#include "types.h"
typedef struct { u8 pad[0x61]; s8 firstLayerCurrentCommandIndex; } UnitActorCommandAnimationPrefixView;
typedef struct { u8 pad[0x10]; UnitActorCommandAnimationPrefixView *animation; } UnitActorCommandCacheEntryPrefixView;
typedef struct { u8 pad[8]; u32 userData; } UnitActorCommandTaskPrefixView;
typedef struct UnitActorCommandQueueRecordView {
    u8 pad[0x10];
    u8 kind;
    u8 facing;
    u16 flags;
    union {
        s32 f14;
        struct { u16 h14; u16 h16; } hh;
        u8 b14;
    } u;
    s32 f18;
    u16 tintColor;
} UnitActorCommandQueueRecordView;
#define h14 u.hh.h14
#define h16_ u.hh.h16
#define b14 u.b14
#define f14 u.f14
typedef struct {
    u8 pad[0x74];
    UnitActorCommandCacheEntryPrefixView *p74;
    u8 pad2[0x4e];
    u16 hc2_;
} Odummy;
typedef struct {
    u8 pad0[0x74];
    UnitActorCommandCacheEntryPrefixView *animationEntry;
    u8 pad1[0xc4 - 0x78];
    UnitActorCommandQueueRecordView *commandHead;
    u8 pad2[0xda - 0xc8];
    u16 actorFlags;
    u8 pad3[0xe4 - 0xdc];
    u32 paletteBuffer;
    u8 pad4[0xec - 0xe8];
    u16 paletteSizeBytes;
} UnitActorCommandQueueActorView;
extern u32 UnitActor_GetUnit(UnitActorCommandQueueActorView *);
extern u32 Unit_GetProperty(u32, u32);
extern u32 UnitActor_GetAnimationIdOrNone(UnitActorCommandQueueActorView *);
extern void UnitActor_ApplyAnimationControlFlags(u32, UnitActorCommandQueueActorView *, u32);
extern u32 UnitActor_SwitchAnimation(u32, UnitActorCommandQueueActorView *, u32, u32, u32, u32, u32);
extern u32 UnitActor_PollPaletteReady(u32, UnitActorCommandQueueActorView *);
extern void UnitActor_UpdatePaletteOverride(UnitActorCommandQueueActorView *);
extern u32 UnitActor_IsAnimationLooping(UnitActorCommandQueueActorView *);
extern void UnitActorManager_SetAnimationLooping(u32, UnitActorCommandQueueActorView *, u32);
extern u32 UnitActor_IsAnimationPaused(UnitActorCommandQueueActorView *);
extern u32 UnitActor_IsAnimationFinished(UnitActorCommandQueueActorView *);
extern u8 *Battle_GetContext(void);
extern u32 UnitActor_PruneAnimationCaches(u32, UnitActorCommandQueueActorView *, u32);
extern void UnitActor_PreloadAnimation(u32, UnitActorCommandQueueActorView *, u32, u32);
extern void UnitActorManager_SetAnimationPaused(u32, UnitActorCommandQueueActorView *, u32);
extern void UnitActor_SetAnimationFrame(UnitActorCommandQueueActorView *, u32);
extern UnitActorCommandTaskPrefixView *Task_Create(u32, u32, u32, u32);
extern u16 UnitActor_GetAnimationId(UnitActorCommandQueueActorView *);
extern u8 UnitActor_GetDirection(UnitActorCommandQueueActorView *);
extern void Sound_PlayBattleEffect(u32);
extern void Task_Pause(u32);
extern void Task_Resume(u32);
extern void UnitActor_SetPaletteUpdatesEnabled(UnitActorCommandQueueActorView *, u32);
extern void UnitActor_ResetPaletteBuffer(UnitActorCommandQueueActorView *);
extern void Palette_AddTint(u32, u32, u32, u32, u32);
extern void UnitActor_BindPaletteOverride(UnitActorCommandQueueActorView *);
extern UnitActorCommandQueueRecordView *List_Remove(UnitActorCommandQueueRecordView *, UnitActorCommandQueueRecordView *);
void UnitActor_ProcessCommandQueue(u32 manager, UnitActorCommandQueueActorView *actor)
{
    UnitActorCommandQueueRecordView *command;
    u32 currentAnimationId;
    Unit_GetProperty(UnitActor_GetUnit(actor), 8);
    command = actor->commandHead;
    goto cond;
body:
    switch (command->kind) {
    case 16:
        currentAnimationId = UnitActor_GetAnimationIdOrNone(actor);
        if (currentAnimationId != command->h14) {
            command->kind = 0;
        } else {
            UnitActor_ApplyAnimationControlFlags(manager, actor, command->flags);
            command->kind = 0xc;
        }
    case 0:
        if (command->kind != 0xc) {
            u32 commandFlags = command->flags;
            u32 secondaryLayerPaletteLoadingEnabled, f80;
            secondaryLayerPaletteLoadingEnabled = (commandFlags & 0x40) ? 1 : 0;
            f80 = (commandFlags & 0x80) ? 1 : 0;
            if (UnitActor_SwitchAnimation(manager, actor, command->h14, command->facing, 0, f80, secondaryLayerPaletteLoadingEnabled) == 0) return;
            UnitActor_ApplyAnimationControlFlags(manager, actor, command->flags);
        }
    case 12:
        command->kind = 0xc;
        if ((command->flags & 0x100) != 0 || command->kind == 0xe) {
            if (UnitActor_PollPaletteReady(manager, actor) == 0) return;
        }
        break;
    case 14:
        UnitActor_UpdatePaletteOverride(actor);
        break;
    case 1:
        if (UnitActor_IsAnimationLooping(actor) != 0) UnitActorManager_SetAnimationLooping(manager, actor, 0);
        if (UnitActor_IsAnimationPaused(actor) != 0) break;
        if (UnitActor_IsAnimationFinished(actor) != 0) break;
        return;
    case 2:
        if (*(u32 *)(Battle_GetContext() + 0x3dd0) != 0) return;
        if (UnitActor_PruneAnimationCaches(manager, actor, command->h14) != 0) break;
        {
            u32 commandFlags = command->flags;
            u32 secondaryLayerPaletteLoadingEnabled, f80;
            secondaryLayerPaletteLoadingEnabled = (commandFlags & 0x40) ? 1 : 0;
            f80 = (commandFlags & 0x80) ? 1 : 0;
            if (UnitActor_SwitchAnimation(manager, actor, command->h14, command->facing, 0, f80, secondaryLayerPaletteLoadingEnabled) == 0) return;
        }
        UnitActor_ApplyAnimationControlFlags(manager, actor, command->flags);
        return;
    case 13:
        if (*(u32 *)(Battle_GetContext() + 0x3dd0) == 0) break;
        return;
    case 3:
        UnitActor_PreloadAnimation(manager, actor, command->h14, 0);
        break;
    case 4:
        if (actor->animationEntry == 0) return;
        if (UnitActor_IsAnimationFinished(actor) == 0) {
            u32 paused = UnitActor_IsAnimationPaused(actor);
            u32 commandFlags = command->flags;
            if (paused == 0) {
                if ((commandFlags & 2) != 0) {
                    if (actor->animationEntry->animation->firstLayerCurrentCommandIndex != 0) return;
                    UnitActorManager_SetAnimationPaused(manager, actor, 1);
                }
            } else {
                if ((commandFlags & 2) == 0) {
                    UnitActorManager_SetAnimationPaused(manager, actor, 0);
                    return;
                }
            }
        }
        UnitActor_SetAnimationFrame(actor, 0);
        UnitActorManager_SetAnimationPaused(manager, actor, 1);
        break;
    case 5: {
        s32 remainingDelay = command->h14 - 1;
        if (remainingDelay > 0) {
            command->h14 = remainingDelay;
            return;
        }
        command->h14 = 0;
        break;
    }
    case 6: {
        UnitActorCommandTaskPrefixView *task = Task_Create(5, command->f14, 0x1000, 0xa9);
        task->userData = command->f18;
        break;
    }
    case 7:
        return;
    case 8: {
        u32 f1 = (actor->actorFlags & 0x100) != 0;
        u32 b = command->b14;
        if (b != 0 && f1) break;
        if (b == 0 && !f1) break;
        actor->actorFlags &= ~0x100;
        actor->actorFlags |= (command->b14 != 0) ? 0x100 : 0;
        command->kind = 0;
        command->h14 = UnitActor_GetAnimationId(actor);
        command->facing = UnitActor_GetDirection(actor);
        command->flags = 1;
        command->flags |= (UnitActor_IsAnimationLooping(actor) != 0) ? 4 : 0;
        command->flags |= (UnitActor_IsAnimationPaused(actor) != 0) ? 2 : 0;
        return;
    }
    case 9:
        if (command->h14 != 0) {
            command->h14 = command->h14 - 1;
            return;
        }
        Sound_PlayBattleEffect(command->h16_);
        break;
    case 10:
        if (command->b14 != 0) {
            Task_Pause(*(u32 *)(Battle_GetContext() + 0xc90c));
        } else {
            Task_Resume(*(u32 *)(Battle_GetContext() + 0xc90c));
        }
        break;
    case 11:
        UnitActor_SetPaletteUpdatesEnabled(actor, command->b14);
        break;
    case 15: {
        u32 colorCount = (u16)(actor->paletteSizeBytes >> 1);
        if (colorCount != 0) {
            UnitActor_ResetPaletteBuffer(actor);
            Palette_AddTint(actor->paletteBuffer, actor->paletteBuffer, command->tintColor, command->f14 >> 12, colorCount);
            UnitActor_BindPaletteOverride(actor);
        }
        if (command->f18 == 0) break;
        if (command->f14 <= 0) break;
        command->f14 = command->f14 - command->f18;
        if (command->f14 < 0) command->f14 = 0;
        return;
    }
    default:
        return;
    }
    actor->commandHead = List_Remove(actor->commandHead, command);
    command->flags = 0;
    command = actor->commandHead;
cond:
    if (command != 0) goto body;
}
