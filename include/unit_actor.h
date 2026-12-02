#ifndef FFTA2_UNIT_ACTOR_H
#define FFTA2_UNIT_ACTOR_H

#include "system_data.h"
#include "sprite_instance.h"

/*
 * The battle unit actor and the actor manager that owns it.
 *
 * Every field below is one that code reaches through a pointer proven to be
 * an actor (a UnitActor_FindFree / UnitActor_FindByUnit / UnitActor_GetOrCreate
 * result, a node of the list at manager + 0x25a0, or an argument passed on to
 * a proven actor parameter). A field is named only where a cited line shows
 * what the code does with it; the others are unk_XX. File references are
 * src/main/ files, spelled out in full.
 *
 * Actor pool: UNIT_ACTOR_POOL_COUNT records of UNIT_ACTOR_SIZE bytes at
 * manager + 0 (UnitActor_FindFree.c:2,12, UnitActor_GetOrCreate.c:38 passes
 * the manager as the pool; UnitActor_Release.c:87 clears 0xf8 bytes). A slot
 * is free when unit == 0 (UnitActor_FindFree.c:9).
 *
 * Bytes 0x1c-0x6f are an embedded sprite instance of 0x54 bytes:
 * SpriteInstance_Init(actor + 0x1c) (UnitActor_GetOrCreate.c:46); the
 * manager's projection instances are the same 0x54-byte objects, with the
 * self key at +0xc and the polygon id at +0x48 (UnitActor_GetOrCreate.c:59-61,
 * here 0x28 and 0x64); UnitActor_CopyRenderInstance.c:5 copies 0x54 bytes
 * from actor + 0x1c. The instance is itself a list node: UnitActor_Release.c:54-55
 * looks up and removes actor + 0x1c by key from another list.
 *
 * Getter prototypes stay in each source: their parameter and return types
 * differ from file to file and are part of the matched code.
 */

#define UNIT_ACTOR_SIZE 0xf8
#define UNIT_ACTOR_POOL_COUNT 18
#define UNIT_ACTOR_COMMAND_SIZE 0x20
#define UNIT_ACTOR_COMMAND_COUNT 0x90
#define UNIT_ACTOR_ANIMATION_CACHE_ENTRY_SIZE 0x14
#define UNIT_ACTOR_ANIMATION_CACHE_ENTRY_COUNT 0x1c
#define UNIT_ACTOR_PROJECTION_INSTANCE_SIZE 0x54
#define UNIT_ACTOR_PROJECTION_INSTANCE_COUNT 5

/* flags (0xda) bits with proven effects; others are described at the field. */
#define UNIT_ACTOR_FLAG_MOVEMENT_PENDING 0x0002 /* tested by UnitActor_HasNoPendingMovementByUnit.c:9 */
#define UNIT_ACTOR_FLAG_ALPHA_LOCKED 0x0040     /* set UnitActor_LockAlphaFactorByUnit.c:10, cleared UnitActor_UnlockAlphaFactorByUnit.c:10; blocks UnitActor_SetAlphaFactorByUnit.c:10 */
#define UNIT_ACTOR_UNIT_ORDER_COUNT 0x18 /* 0x25c8 + 0x18 * 4 = 0x2628 (frameSequenceState) */
#define UNIT_ACTOR_FRAME_SEQUENCE_SIZE 0x1c
#define UNIT_ACTOR_FRAME_SEQUENCE_COUNT 4
#define UNIT_ACTOR_FRAME_SEQUENCE_ACTIVE 0x1
#define UNIT_ACTOR_FRAME_SEQUENCE_ALTERNATE 0x2
#define UNIT_ACTOR_MANAGER_SIZE 0x26b4
#define UNIT_ACTOR_MANAGER_BATTLE_CONTEXT_OFFSET 0x9db8 /* BattleContextRuntime.c:177 */

/* instanceFlags bits whose effect the code shows */
#define UNIT_ACTOR_INSTANCE_FLAG_VISIBLE 0x1 /* UnitActor_SetVisible.c:5, UnitActor_IsVisible.c:3 */

struct SpriteAnimation;

/*
 * Command kinds (UnitActorCommand.kind, 0x10): the cases of the switch in
 * UnitActor_ProcessCommandQueue.c:40. A case that returns leaves the command
 * at the head for the next call; one that breaks removes it (:174-175).
 */
#define UNIT_ACTOR_COMMAND_KIND_SWITCH_ANIMATION 0x0     /* UnitActor_QueueAnimationCommand.c:6, UnitActor_QueueTurnByUnit.c:64,82; UnitActor_SwitchAnimation, then becomes ANIMATION_SWITCHED (UnitActor_ProcessCommandQueue.c:49-59) */
#define UNIT_ACTOR_COMMAND_KIND_WAIT_ANIMATION 0x1       /* UnitActor_QueueAnimationWait.c:11; waits until the animation is paused or finished (UnitActor_ProcessCommandQueue.c:67-71) */
#define UNIT_ACTOR_COMMAND_KIND_ANIMATION_CACHE_CLEANUP 0x2 /* UnitActor_QueueAnimationCacheCleanup.c:6, UnitActor_QueueStateAnimationTransition.c:52; waits for sprite loads, UnitActor_PruneAnimationCaches, else switches (UnitActor_ProcessCommandQueue.c:72-83) */
#define UNIT_ACTOR_COMMAND_KIND_PRELOAD_ANIMATION 0x3    /* UnitActor_QueueAnimationPreload.c:10; UnitActor_PreloadAnimation (UnitActor_ProcessCommandQueue.c:87-89) */
#define UNIT_ACTOR_COMMAND_KIND_PAUSE_AT_FIRST_FRAME 0x4 /* UnitActor_QueueStateAnimationTransition.c:26; frame 0, paused (UnitActor_ProcessCommandQueue.c:90-109) */
#define UNIT_ACTOR_COMMAND_KIND_DELAY 0x5                /* UnitActor_QueueTurnByUnit.c:88; counts delay.remainingSteps down (UnitActor_ProcessCommandQueue.c:110-118) */
#define UNIT_ACTOR_COMMAND_KIND_START_TASK 0x6           /* UnitActor_QueueDisplacement.c:23, UnitActor_QueueFade.c:19, UnitActor_QueuePairedFadeTransition.c:36, UnitActor_QueuePositionMove.c:22, UnitActor_QueueScaledAnimationSwitch.c:24, UnitActor_QueueWeaponTileAnimation.c:23; Task_Create (UnitActor_ProcessCommandQueue.c:119-123) */
#define UNIT_ACTOR_COMMAND_KIND_WAIT_TASK 0x7            /* queued after each START_TASK (UnitActor_QueueDisplacement.c:37, UnitActor_QueueFade.c:27); never removed by the queue (UnitActor_ProcessCommandQueue.c:124-125, UnitActor_IsWaitingForTask.c:6); the task runners remove the head command (UnitActor_RunFadeInTask.c:47-48, UnitActor_RunDisplacementTask.c:201-202) */
#define UNIT_ACTOR_COMMAND_KIND_SET_ACTOR_FLAG_100 0x8   /* no enqueuer seen; sets actor flags bit 0x100 from actorFlag.set, then becomes a SWITCH_ANIMATION to the current animation (UnitActor_ProcessCommandQueue.c:126-140) */
#define UNIT_ACTOR_COMMAND_KIND_SOUND_EFFECT 0x9         /* UnitActor_QueueSoundEffect.c:7; Sound_PlayBattleEffect after the delay (UnitActor_ProcessCommandQueue.c:141-147) */
#define UNIT_ACTOR_COMMAND_KIND_BATTLE_TASK_PAUSE 0xa    /* UnitActor_QueueBattleTaskPause.c:7; Task_Pause / Task_Resume of the battle script task (UnitActor_ProcessCommandQueue.c:148-154; battle context + 0xc90c = BattleContext.task) */
#define UNIT_ACTOR_COMMAND_KIND_PALETTE_UPDATES_ENABLED 0xb /* UnitActor_QueuePaletteUpdatesEnabled.c:9; UnitActor_SetPaletteUpdatesEnabled (UnitActor_ProcessCommandQueue.c:155-157) */
#define UNIT_ACTOR_COMMAND_KIND_ANIMATION_SWITCHED 0xc   /* written by the consumer after a switch (UnitActor_ProcessCommandQueue.c:47,59) and by UnitActor_GetOrCreate.c:80; waits for the palette when FLAG_WAIT_PALETTE_READY (UnitActor_ProcessCommandQueue.c:58-63) */
#define UNIT_ACTOR_COMMAND_KIND_WAIT_SPRITE_LOADS 0xd    /* UnitActor_QueueAnimationPreload.c:8,13; waits while battle context + 0x3dd0 (SpriteResourceCache.pendingLoads) != 0 (UnitActor_ProcessCommandQueue.c:84-86) */
#define UNIT_ACTOR_COMMAND_KIND_PALETTE_OVERRIDE_UPDATE 0xe /* UnitActor_QueuePaletteOverrideUpdate.c:8; UnitActor_UpdatePaletteOverride (UnitActor_ProcessCommandQueue.c:64-66) */
#define UNIT_ACTOR_COMMAND_KIND_PALETTE_TINT 0xf         /* UnitActor_QueuePaletteTint.c:9; Palette_AddTint, stepping the strength down (UnitActor_ProcessCommandQueue.c:158-170) */
#define UNIT_ACTOR_COMMAND_KIND_STATE_ANIMATION 0x10     /* UnitActor_QueueStateAnimationTransition.c:43; SWITCH_ANIMATION unless animation.animationId is already current (UnitActor_ProcessCommandQueue.c:41-48) */

/*
 * UnitActorCommand.flags (0x12) bits. The animation control bits go to
 * UnitActor_ApplyAnimationControlFlags (UnitActor_ProcessCommandQueue.c:46,56,82).
 */
#define UNIT_ACTOR_COMMAND_FLAG_IN_USE 0x0001            /* free when clear (UnitActor_FindFreeCommand.c:8); set UnitActor_EnqueueCommand.c:8, UnitActor_PrependCommand.c:8; the whole field cleared on removal (UnitActor_ProcessCommandQueue.c:175, UnitActor_RunFadeInTask.c:47) */
#define UNIT_ACTOR_COMMAND_FLAG_PAUSED 0x0002            /* UnitActorManager_SetAnimationPaused (UnitActor_ApplyAnimationControlFlags.c:14); PAUSE_AT_FIRST_FRAME tests it (UnitActor_ProcessCommandQueue.c:96,101); from UnitActor_IsAnimationPaused (:138, UnitActor_QueueTurnByUnit.c:55) */
#define UNIT_ACTOR_COMMAND_FLAG_LOOPING 0x0004           /* UnitActorManager_SetAnimationLooping (UnitActor_ApplyAnimationControlFlags.c:13); from UnitActor_IsAnimationLooping (UnitActor_ProcessCommandQueue.c:137, UnitActor_QueueTurnByUnit.c:56) */
#define UNIT_ACTOR_COMMAND_FLAG_INSTANCE_200000 0x0008   /* sets instanceFlags 0x200000 (UnitActor_ApplyAnimationControlFlags.c:24-25) */
#define UNIT_ACTOR_COMMAND_FLAG_INSTANCE_400000 0x0010   /* sets instanceFlags 0x400000 (UnitActor_ApplyAnimationControlFlags.c:26) */
#define UNIT_ACTOR_COMMAND_FLAG_INSTANCE_800000 0x0020   /* sets instanceFlags 0x800000 (UnitActor_ApplyAnimationControlFlags.c:27) */
#define UNIT_ACTOR_COMMAND_FLAG_FORCE_LAYER_PALETTES 0x0040 /* UnitActor_ForceLayerPalettes (UnitActor_ApplyAnimationControlFlags.c:15); secondaryLayerPaletteLoadingEnabled of UnitActor_SwitchAnimation (UnitActor_ProcessCommandQueue.c:53,78) */
#define UNIT_ACTOR_COMMAND_FLAG_0080 0x0080              /* argument f of UnitActor_SwitchAnimation (UnitActor_ProcessCommandQueue.c:54-55,79-80), passed on to UnitActor_LoadAnimation (UnitActor_SwitchAnimation.c:19,29); effect not traced */
#define UNIT_ACTOR_COMMAND_FLAG_WAIT_PALETTE_READY 0x0100 /* ANIMATION_SWITCHED waits for UnitActor_PollPaletteReady (UnitActor_ProcessCommandQueue.c:60-61); 0x101 at UnitActor_GetOrCreate.c:81 */
#define UNIT_ACTOR_COMMAND_FLAG_DOUBLE_ANIMATION_STEP 0x0200 /* UnitActorManager_SetDoubleAnimationStepEnabled (UnitActor_ApplyAnimationControlFlags.c:17); from actor flags 0x800 (UnitActor_QueueStateAnimationTransition.c:36) */
#define UNIT_ACTOR_COMMAND_FLAG_ALTERNATE_FRAME_ANIMATION_STEP 0x0400 /* UnitActorManager_SetAlternateFrameAnimationStepEnabled (UnitActor_ApplyAnimationControlFlags.c:16); from actor flags 0x1000 (UnitActor_QueueStateAnimationTransition.c:37) */
#define UNIT_ACTOR_COMMAND_FLAG_REBUILD_PALETTE 0x0800   /* refresh the palette effect mode and rebuild the buffer when palette updates are enabled (UnitActor_ApplyAnimationControlFlags.c:18-22); set UnitActor_QueueStateAnimationTransition.c:31 */

/*
 * A unit actor command: one step of an actor's command queue. Records live in
 * UnitActorManager.commands; UnitActor_FindFreeCommand.c:8-9 returns the first
 * one without FLAG_IN_USE. UnitActor_EnqueueCommand.c:7-9 and
 * UnitActor_PrependCommand.c:7-9 set flags = FLAG_IN_USE and link it at the
 * tail or head of UnitActor.commandHead; nothing else is written when a
 * record is taken. UnitActorManager_ProcessCommandQueues.c:6-12 calls
 * UnitActor_ProcessCommandQueue once per active actor, which runs the list
 * from the head. START_TASK passes task.callback and task.context to a new
 * task; the task runners clear and remove the head command when they finish
 * (UnitActor_RunFadeOutTask.c:50-51).
 *
 * The producers, the consumer and the task runners all use this type, and
 * UnitActor.commandHead is a UnitActorCommand *; no source keeps a local
 * command view.
 */
typedef struct UnitActorCommand UnitActorCommand;
struct UnitActorCommand {
    struct UnitActorCommand *next;  /* 0x00 list link: List_Append.c:15-18 (UnitActor_EnqueueCommand.c:9), List_Prepend.c:11 (UnitActor_PrependCommand.c:9); walked UnitActor_QueueTurnByUnit.c:43-45 */
    struct UnitActorCommand *prev;  /* 0x04 list link: List_Append.c:19, List_Remove.c:10-21 (UnitActor_ProcessCommandQueue.c:174); walked back UnitActor_QueueTurnByUnit.c:59 */
    u32 unk_08;                     /* 0x08 no access seen */
    u32 unk_0c;                     /* 0x0c no access seen */
    u8 kind;                        /* 0x10 UNIT_ACTOR_COMMAND_KIND_*: UnitActor_ProcessCommandQueue.c:40; rewritten there (:44,47,59,133) */
    u8 facing;                      /* 0x11 direction for the switch: UnitActor_SwitchAnimation argument (UnitActor_ProcessCommandQueue.c:55,80); UnitActor_GetDirection (UnitActor_QueueFade.c:21, UnitActor_ProcessCommandQueue.c:135), Unit_GetBattleSlotProperty(.., 0x30) (UnitActor_QueueStateAnimationTransition.c:53), 0 (UnitActor_QueueAnimationWait.c:14) */
    u16 flags;                      /* 0x12 UNIT_ACTOR_COMMAND_FLAG_*: UnitActor_FindFreeCommand.c:8, UnitActor_ProcessCommandQueue.c:46,136-138,175 */
    union {                         /* 0x14 payload, by kind */
        struct {                    /* SWITCH_ANIMATION, ANIMATION_CACHE_CLEANUP, PRELOAD_ANIMATION, PAUSE_AT_FIRST_FRAME, STATE_ANIMATION */
            u16 animationId;        /* 0x14 UnitActor_QueueAnimationCommand.c:7, UnitActor_QueueAnimationCacheCleanup.c:7, UnitActor_QueueAnimationPreload.c:11, UnitActor_QueueStateAnimationTransition.c:24,41; read UnitActor_ProcessCommandQueue.c:43,55,74,80,88; written :134 (SET_ACTOR_FLAG_100 turned SWITCH_ANIMATION); for kinds 0 and 4 UnitActor_QueueTurnByUnit.c:52-54 */
        } animation;
        struct {                    /* WAIT_ANIMATION */
            u16 unk_14;             /* 0x14 0 (UnitActor_QueueAnimationWait.c:12); no reader */
        } animationWait;
        struct {                    /* DELAY */
            u16 remainingSteps;     /* 0x14 UnitActor_QueueTurnByUnit.c:89; counted down UnitActor_ProcessCommandQueue.c:111-116 */
        } delay;
        struct {                    /* START_TASK */
            void *callback;         /* 0x14 the task runner (UnitActor_QueueFade.c:22, UnitActor_QueueDisplacement.c:26); Task_Create argument (UnitActor_ProcessCommandQueue.c:120) */
            void *context;          /* 0x18 Mem_AllocHeap5 block (UnitActor_QueueFade.c:23, UnitActor_QueuePairedFadeTransition.c:40); stored at task + 8 (UnitActor_ProcessCommandQueue.c:121) */
        } task;
        struct {                    /* SET_ACTOR_FLAG_100 */
            u8 set;                 /* 0x14 actor flags bit 0x100 = set != 0 (UnitActor_ProcessCommandQueue.c:128-132) */
        } actorFlag;
        struct {                    /* SOUND_EFFECT */
            u16 delaySteps;         /* 0x14 UnitActor_QueueSoundEffect.c:8,12; counted down UnitActor_ProcessCommandQueue.c:142-143 */
            u16 soundEffectId;      /* 0x16 UnitActor_QueueSoundEffect.c:11; Sound_PlayBattleEffect (UnitActor_ProcessCommandQueue.c:146) */
        } soundEffect;
        struct {                    /* BATTLE_TASK_PAUSE */
            u8 pause;               /* 0x14 UnitActor_QueueBattleTaskPause.c:8; pause if != 0, else resume (UnitActor_ProcessCommandQueue.c:149-153) */
        } battleTaskPause;
        struct {                    /* PALETTE_UPDATES_ENABLED */
            u8 enabled;             /* 0x14 UnitActor_QueuePaletteUpdatesEnabled.c:11; UnitActor_ProcessCommandQueue.c:156 */
        } paletteUpdates;
        struct {                    /* PALETTE_TINT */
            s32 strength;           /* 0x14 20.12: tintStrength << 12 (UnitActor_QueuePaletteTint.c:10); >> 12 to Palette_AddTint (UnitActor_ProcessCommandQueue.c:162); stepped down to 0 (:166-168) */
            s32 step;               /* 0x18 strength / stepCount, at least 1 (UnitActor_QueuePaletteTint.c:16-17); 0 when stepCount < 0 (:12-13): one tint, then removed (UnitActor_ProcessCommandQueue.c:165); subtracted :167 */
            u16 color;              /* 0x1c UnitActor_QueuePaletteTint.c:11; Palette_AddTint (UnitActor_ProcessCommandQueue.c:162) */
            u8 unk_1e[2];           /* 0x1e no access seen */
        } tint;
    };
};
SYSTEM_DATA_ASSERT_SIZE(UnitActorCommand, UNIT_ACTOR_COMMAND_SIZE);

/*
 * An actor animation cache entry: a list node that holds one sprite
 * animation (SpriteAnimation in sprite_resource.h). Entries live in
 * UnitActorManager.animationCacheEntries (free while animation == 0,
 * UnitActorManager_FindFreeAnimationCacheEntry.c:9) and sit on an actor's
 * animationCacheList0/1 or a manager projectionCacheHeads list; the actor's
 * current one is UnitActor.animationEntry. Released entries are cleared whole
 * (UnitActor_TryReleaseAnimationCacheForModeZero.c:25,
 * UnitActorManager_ReleaseProjectionAnimationCacheEntries.c:29).
 */
typedef struct UnitActorAnimationCacheEntry {
    struct UnitActorAnimationCacheEntry *next; /* 0x00 list link: UnitActor_FindAnimationListNodeByKey.c:10, UnitActor_RecycleAnimationCacheEntry.c:22 */
    struct UnitActorAnimationCacheEntry *prev; /* 0x04 list link: walked back by UnitActor_RecycleAnimationCacheEntry.c:30; List_Remove.c:10-21 */
    u32 unk_08;                     /* 0x08 no access seen in actor code */
    u32 cacheKey;                   /* 0x0c animationId | resourceId << 16 (UnitActor_LoadAnimationCacheEntry.c:149, UnitActorManager_LoadProjectionAnimationCacheEntries.c:57); compared UnitActor_PruneAnimationCaches.c:15; list key (UnitActor_LoadAnimationCacheEntry.c:64); low half = animation id (UnitActor_TryReleaseAnimationCacheForModeZero.c:23) */
    struct SpriteAnimation *animation; /* 0x10 SpriteAnim_Create result (UnitActor_LoadAnimationCacheEntry.c:127,137) or a shared one (:131-132); 0 = free (UnitActorManager_FindFreeAnimationCacheEntry.c:9, UnitActor_RecycleAnimationCacheEntry.c:61, UnitActor_Release.c:58) */
} UnitActorAnimationCacheEntry;
SYSTEM_DATA_ASSERT_SIZE(UnitActorAnimationCacheEntry, UNIT_ACTOR_ANIMATION_CACHE_ENTRY_SIZE);

typedef struct UnitActor {
    struct UnitActor *next;         /* 0x00 list link: List_Prepend.c:11, UnitActor_GetOrCreate.c:71, UnitActor_FindAtTile.c:14 */
    struct UnitActor *prev;         /* 0x04 list link: List_Remove.c:10-21 on the actor, UnitActor_Release.c:48 */
    u32 unk_08;                     /* 0x08 declared u32 by views (DualScreen3DRuntime.c, EfxElementSceneColor.c); no access seen */
    u32 unit;                       /* 0x0c UnitActor_GetOrCreate.c:45, UnitActor_GetUnit.c:3; list key (List_FindByKey.c:13); 0 = free slot */
    u32 randomState;                /* 0x10 LCG state: UnitActor_NextRandomU16.c:6-8 */
    u32 randomMultiplier;           /* 0x14 0x5d588b65 (UnitActor_GetOrCreate.c:41) */
    u32 randomIncrement;            /* 0x18 0x269ec3 (UnitActor_GetOrCreate.c:42) */
    union {
        SpriteInstance instance;    /* 0x1c the embedded sprite instance (0x54 bytes), see above; instance offset = actor offset - 0x1c */
        struct {                    /* 0x1c the same bytes under the actor's own field names */
            void *instanceNext;             /* 0x1c instance list link: UnitActor_Release.c:54-55 */
            void *instancePrev;             /* 0x20 instance list link: UnitActor_Release.c:55 (List_Remove) */
            u8 unk_24[4];                   /* 0x24 */
            void *instanceKey;              /* 0x28 = actor + 0x1c (UnitActor_GetOrCreate.c:49); key read at node + 0xc */
            u32 instanceFlags;              /* 0x2c UnitActor_SetVisible.c:5, UnitActor_SetTileVertexColorUpdatesEnabled.c:11 */
            union {
                struct {
                    s16 worldX;             /* 0x30 UnitActor_SetWorldPosition.c:3, UnitActor_GetWorldPosition.c:5 */
                    s16 worldHeight;        /* 0x32 = Map_GetMovementSurfaceHeight(worldX, worldZ) (UnitActor_RunDisplacementTask.c:138); UnitActor_SetWorldPosition.c:3 */
                    s16 worldZ;             /* 0x34 */
                };
                struct {                    /* 0x30 the same halfwords read unsigned (UnitActorManager_UpdateProjectionCopies.c, UnitActor_RunMovementWithCameraTracking.c) */
                    u16 worldXBits;
                    u16 worldHeightBits;
                    u16 worldZBits;
                };
            };
            s16 unk_36;                     /* 0x36 set to -1 (UnitActor_SetTileVertexColorUpdatesEnabled.c:13) */
            s16 unk_38;                     /* 0x38 set to -1 (UnitActor_SetTileVertexColorUpdatesEnabled.c:14) */
            s16 unk_3a;                     /* 0x3a set to -1 (UnitActor_SetTileVertexColorUpdatesEnabled.c:15) */
            u16 unk_3c;                     /* 0x3c read with 0x3e, 0x40 by UnitActor_GetEffectiveRenderPosition.c:11-12 */
            u16 unk_3e;                     /* 0x3e */
            u16 unk_40;                     /* 0x40 */
            u8 unk_42[0x4c - 0x42];         /* 0x42 */
            u32 scale0;                     /* 0x4c UnitActor_SetScale.c:12; 0x1000 restored (UnitActor_RunShrinkingAnimationSwitchTask.c:45) (name from the setter) */
            u32 scale1;                     /* 0x50 UnitActor_SetScale.c:13 (name from the setter) */
            s8 pivot0;                      /* 0x54 UnitActor_SetPivot.c:7; read signed (ldrsb, SpriteAnim_Draw: instance pivotX) (name from the setter) */
            s8 pivot1;                      /* 0x55 UnitActor_SetPivot.c:8; read signed (ldrsb, SpriteAnim_Draw: instance pivotY) (name from the setter) */
            s8 unk_56;                      /* 0x56 UnitActor_RunAnimationSwitchFadeTask.c:26,59 */
            s8 unk_57;                      /* 0x57 UnitActor_RunAnimationSwitchFadeTask.c:27,41 */
            u16 rotation;                   /* 0x58 UnitActor_SetRotation.c:13 (name from the setter) */
            u8 alpha;                       /* 0x5a UnitActor_SetAlpha.c:7; 0x1f at creation (UnitActor_GetOrCreate.c:44) (name from the setter) */
            u8 unk_5b;                      /* 0x5b */
            s16 depthOffset;                /* 0x5c UnitActor_SetDepthOffsetByUnit.c:9; read signed UnitActor_DrawGroundEffects.c:155 (name from the setter) */
            u8 unk_5e[2];                   /* 0x5e */
            u16 color;                      /* 0x60 UnitActor_SetColor.c:7, UnitActor_GetColor.c:9; 0x7fff at creation (name from the setter) */
            u8 unk_62[2];                   /* 0x62 */
            u32 polygonId;                  /* 0x64 UnitActor_ChoosePolygonId result (UnitActor_GetOrCreate.c:47-48), UnitActor_IsPolygonIdInUse.c:16 */
            void *positionCallback;         /* 0x68 UnitActor_SetPositionCallback.c:5, UnitActor_SetTileVertexColorUpdatesEnabled.c:7,10 (name from the setter) */
            void *positionCallbackArg;      /* 0x6c = actor (UnitActor_SetTileVertexColorUpdatesEnabled.c:8) */
        };
    };
    void *positionSource;           /* 0x70 UnitActor_SetPositionSource.c:3, UnitActor_GetEffectiveTilePosition.c:6 (name from the setter) */
    UnitActorAnimationCacheEntry *animationEntry; /* 0x74 current animation cache entry: written UnitActor_LoadAnimationCacheEntry.c:55,110,160; UnitActor_GetDirection.c:9 */
    UnitActorAnimationCacheEntry *animationCacheList0; /* 0x78 cache entry list head (List_Prepend UnitActor_LoadAnimationCacheEntry.c:171); released one by one in UnitActor_Release.c:49-62 */
    UnitActorAnimationCacheEntry *animationCacheList1; /* 0x7c cache entry list head (List_Prepend UnitActor_LoadAnimationCacheEntry.c:169); UnitActor_Release.c:67-80; list chosen by cache index (UnitActor_LoadAnimationCacheEntry.c:87-92) */
    u16 unk_80;                     /* 0x80 0 (UnitActor_BeginMovementPath.c:6) */
    s16 unk_82;                     /* 0x82 BeginMovementPath argument (UnitActor_BeginMovementPath.c:5); read signed by StepMovementCommands */
    s16 unk_84;                     /* 0x84 0 (UnitActor_BeginMovementPath.c:7); read signed 28 times by StepMovementCommands */
    union {
        u8 unk_86;                  /* 0x86 whole byte: UnitActor_StepMovementCommands.c tests bits 0, 1 and toggles bit 0 */
        struct {
            u8 unk_86_0 : 1;        /* 0x86 bit 0 (UnitActor_BeginMovementPath.c, UnitActor_DetachMovementPath.c) */
            u8 unk_86_1 : 1;        /* 0x86 bit 1 (UnitActor_BeginMovementPath.c, UnitActor_DetachMovementPath.c) */
        };
    };
    u8 unk_87;                      /* 0x87 */
    u8 *movementPath;               /* 0x88 UnitActor_BeginMovementPath.c:8; returned by UnitActor_DetachMovementPath.c:5; Mem_Free in UnitActor_Release.c:81 */
    union {                         /* 0x8c movement workspace: UnitActor_StepMovementCommands.c alone uses it, as s32, float, s16, u16 and u8 at overlapping offsets */
        u8 unk_8c[0xc0 - 0x8c];
        union {
            u8 u8s[0xc0 - 0x8c];
            s16 s16s[(0xc0 - 0x8c) / 2];
            u16 u16s[(0xc0 - 0x8c) / 2];
            s32 s32s[(0xc0 - 0x8c) / 4];
            float f32s[(0xc0 - 0x8c) / 4];
        } movementWork;
    };
    void *tileSearchRequest;        /* 0xc0 Battle_CancelTileSearchRequest + Mem_Free (UnitActor_Release.c:82-84) */
    UnitActorCommand *commandHead;  /* 0xc4 command list head: UnitActor_EnqueueCommand.c:9 (List_Append), UnitActor_PrependCommand.c:9 (List_Prepend), UnitActor_IsQueueEmpty.c:5; run from the head by UnitActor_ProcessCommandQueue.c:37,174-176 */
    SpriteInstanceVec3 groundEffectProjectedPosition; /* 0xc8 signed screen X/Y/depth */
    s16 groundEffectCornerDepths[2];                  /* 0xce additional footprint depths */
    SpriteInstanceVec3 groundEffectWorldPosition;     /* 0xd2 cached projection input */
    u16 paletteEffectMode;          /* 0xd8 UnitActor_RefreshPaletteEffectMode.c:14,29, UnitActor_SetPaletteDesaturationEnabled.c:6 (name from the setter) */
    union {
        u16 flags;                  /* 0xda bit masks: UnitActor_ProcessCommandQueue.c:126-131 (0x100), UnitActorManager_UpdateActorVisualStates.c:129-139 (4) */
        struct {                    /* 0xda single-bit view of flags (UnitActor_BeginMovementPath.c, UnitActor_DetachMovementPath.c) */
            u16 flags_0 : 1;        /* bit 0 */
            u16 movementPending : 1; /* bit 1 = UNIT_ACTOR_FLAG_MOVEMENT_PENDING; set UnitActor_BeginMovementPath.c, cleared UnitActor_DetachMovementPath.c */
        };
    };
    s8 unk_dc;                      /* 0xdc UnitActor_CalculateAvoidanceOffsetDirection out (UnitActorManager_UpdateMovementAvoidanceOffsets.c:43) */
    s8 unk_dd;                      /* 0xdd same call, second out pointer */
    s16 unk_de;                     /* 0xde UnitActorManager_UpdateMovementAvoidanceOffsets.c:45,55,65 */
    s16 unk_e0;                     /* 0xe0 UnitActorManager_UpdateMovementAvoidanceOffsets.c:46,56,66 */
    u8 unk_e2[2];                   /* 0xe2 */
    u32 paletteBuffer;              /* 0xe4 Mem_AllocHeap6 (UnitActor_PreparePaletteBuffer.c:36), Mem_Free (UnitActor_ReleasePaletteBuffer.c:9-10) */
    u32 sourcePalette;              /* 0xe8 from UnitActor_GetSourcePalette (UnitActor_PreparePaletteBuffer.c:22,35) */
    u16 paletteByteCount;           /* 0xec UnitActor_GetSourcePalette result (UnitActor_PreparePaletteBuffer.c:22,33) */
    u8 unk_ee;                      /* 0xee cleared with the buffer (UnitActor_ReleasePaletteBuffer.c:12) */
    u8 alphaFactor;                 /* 0xef 0x1f at creation (UnitActor_GetOrCreate.c:51); set by UnitActor_SetAlphaFactorByUnit.c:11 unless UNIT_ACTOR_FLAG_ALPHA_LOCKED; ground effects use alphaFactor * alpha / 31 (UnitActor_DrawGroundEffects.c:147) */
    u32 task;                       /* 0xf0 Task_Kill then 0 (UnitActor_Release.c:63-65) */
    u8 unk_f4;                      /* 0xf4 bit masks: UnitActor_SetScale.c 0x10, UnitActor_SetPivot.c 0x20, UnitActor_PreparePaletteBuffer.c:29 0x40 */
    u8 unk_f5[3];                   /* 0xf5 */
} UnitActor;
SYSTEM_DATA_ASSERT_SIZE(UnitActor, UNIT_ACTOR_SIZE);

void UnitActor_UpdateProjectedPositionAndDepth(UnitActor *actor, s32 worldX, s32 worldHeight,
    s32 worldZ, u32 applySplashDepthBias, s16 *drawCornerDepths);

/*
 * The actor manager, embedded in the battle context at +0x9db8
 * (BattleContextRuntime.c:177; Battle_GetContext() + 0x9db8 is passed to
 * UnitActor_FindByUnit, e.g. UnitActor_SetVisibleByUnit.c:8).
 * UnitActorManager_Init.c:13 clears UNIT_ACTOR_MANAGER_SIZE bytes.
 */
typedef struct UnitActorFrameSequenceEntry {
    struct UnitActorFrameSequenceEntry *next;
    struct UnitActorFrameSequenceEntry *prev;
    u8 pad08[8];
    SpriteInstanceVec3 projectedPosition; /* 0x10 signed screen X, Y and depth */
    u8 framesRemaining;
    u8 drawFrameIndex;
    u8 nextFrameIndex;
    u8 flags;
    u8 pad1a[2];
} UnitActorFrameSequenceEntry;
SYSTEM_DATA_ASSERT_SIZE(UnitActorFrameSequenceEntry, UNIT_ACTOR_FRAME_SEQUENCE_SIZE);

typedef struct UnitActorFrameSequenceState {
    UnitActorFrameSequenceEntry entries[UNIT_ACTOR_FRAME_SEQUENCE_COUNT];
    UnitActorFrameSequenceEntry *head; /* 0x70 active entries */
    void *frameRuntime;               /* 0x74 loaded by UnitActorManager_CreateSplashFrame */
    u8 unitActionOrTransitionFlag : 1; /* 0x78 blocks enqueue while set */
    u8 pad79[3];
} UnitActorFrameSequenceState;
SYSTEM_DATA_ASSERT_SIZE(UnitActorFrameSequenceState, 0x7c);

typedef struct UnitActorManager {
    UnitActor actors[UNIT_ACTOR_POOL_COUNT];                    /* 0x0000 UnitActor_FindFree.c:9-12 */
    struct UnitActorCommand commands[UNIT_ACTOR_COMMAND_COUNT]; /* 0x1170 UnitActor_FindFreeCommand.c:8-13; free without UNIT_ACTOR_COMMAND_FLAG_IN_USE */
    UnitActorAnimationCacheEntry animationCacheEntries[UNIT_ACTOR_ANIMATION_CACHE_ENTRY_COUNT]; /* 0x2370 UnitActorManager_FindFreeAnimationCacheEntry.c:9-12; free while animation == 0 */
    UnitActor *activeActorHead;     /* 0x25a0 UnitActor_GetOrCreate.c:71 (List_Prepend), UnitActor_Release.c:48, UnitActor_FindByUnit.c:3 */
    u32 spriteAnimManager;          /* 0x25a4 UnitActorManager_Init.c:14 (= battle context + 0x3dec, BattleContextRuntime.c:176-177); SpriteAnim_Release(UnitActor_Release.c:31) */
    UnitActor *projectionActor;     /* 0x25a8 UnitActor_GetOrCreate.c:68; 0 in UnitActor_Release.c:44 */
    u8 *projectionInstances;        /* 0x25ac 5 x 0x54 bytes (UnitActor_GetOrCreate.c:54-61); Mem_Free UnitActor_Release.c:41 */
    UnitActorAnimationCacheEntry **projectionAnimationEntries; /* 0x25b0 0x14 bytes (UnitActor_GetOrCreate.c:66-67): the bound entry per projection, 0 = none (UnitActorManager_SetGroupAnimationFrame.c:20-21,25, UnitActorManager_BindProjectionAnimations.c:32-40); Mem_Free UnitActor_Release.c:41 */
    UnitActorAnimationCacheEntry *projectionCacheHeads[UNIT_ACTOR_PROJECTION_INSTANCE_COUNT]; /* 0x25b4 cache entry list heads (UnitActorManager_LoadProjectionAnimationCacheEntries.c:35,60); UnitActor_Release.c:27-39 */
    union {
        u32 unk_25c8;               /* 0x25c8 first entry of unitOrder: battle context + 0xc380 (ScriptBuiltin_GetFirstOrderedUnit.c:9) */
        u32 unitOrder[UNIT_ACTOR_UNIT_ORDER_COUNT]; /* 0x25c8 built by Battle_BuildUnitOrder (Battle_RebuildUnitOrderList.c:11-17, count 0x18; entry 0 tested); read as 32-bit units by Battle_CopyCachedUnitOrder.c, Battle_FindCachedUnitOrderIndex.c (index < 0x18) */
    };
    UnitActorFrameSequenceState frameSequenceState; /* 0x2628 .. 0x26a3 */
    void *unk_26a4;                 /* 0x26a4 written UnitActorManager_CreateShadowFrame.c:8 */
    void *unk_26a8;                 /* 0x26a8 written UnitActorManager_CreateXLShadowFrame.c:8 */
    u8 unk_26ac;                    /* 0x26ac UnitActorManager_SetPaletteTintMode.c:5 */
    u8 unk_26ad;                    /* 0x26ad bits 0 (UnitActorManager_Init.c:15, UnitActorManager_SetRecycledAnimationCachePreference.c:5), 1 and 3 (UnitActorManager_SetPaletteEffectsEnabled.c:8-21) */
    u16 unk_26ae;                   /* 0x26ae UnitActorManager_SetUnitOrderReadinessCost.c:5 */
    u8 unk_26b0;                    /* 0x26b0 0x1f (UnitActorManager_Init.c:16), UnitActorManager_SetPalettePulseSuppressed.c:20 */
    u8 unk_26b1[3];                 /* 0x26b1 */
} UnitActorManager;
SYSTEM_DATA_ASSERT_SIZE(UnitActorManager, UNIT_ACTOR_MANAGER_SIZE);

UnitActorFrameSequenceEntry *UnitActorManager_FindUnusedFrameSequenceSlot(UnitActorFrameSequenceEntry *entries);
void UnitActorManager_QueueFrameSequenceAtTile(UnitActorFrameSequenceState *state, s32 tileX, u8 tileY,
    u32 useAlternateFrames, u32 enteringSurface);
void UnitActorManager_DrawFrameSequences(UnitActorFrameSequenceState *state);
void UnitActorManager_StepFrameSequences(UnitActorFrameSequenceState *state);
void UnitActorManager_StepFrameSequenceEntry(UnitActorFrameSequenceState *state, UnitActorFrameSequenceEntry *entry);

#endif
