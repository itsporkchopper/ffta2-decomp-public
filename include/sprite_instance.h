#ifndef FFTA2_SPRITE_INSTANCE_H
#define FFTA2_SPRITE_INSTANCE_H

#include "types.h"
#include "assert_size.h"

/*
 * A sprite instance: one placement of a sprite animation in the world, with
 * its own position, projection, scale, rotation, alpha, color and polygon id.
 * An animation draws every instance on the list at animation + 0x150
 * (SpriteAnim_Draw.c:30,90-92; SpriteAnim_AttachInstance.c:7 and
 * SpriteAnim_DetachInstance.c:7 add and remove nodes). SpriteInstance_Init.c:8
 * and SpriteInstance_InitForProjection.c:12 clear SPRITE_INSTANCE_SIZE bytes.
 *
 * Every field below is one that code reaches through a pointer proven to be
 * an instance (a SpriteInstance_* parameter, a node of an animation's +0x150
 * list, a UnitActor_GetRenderInstanceByUnit result, an actor's positionSource,
 * or one of the containers below). A field is named only where a cited line
 * shows what the code does with it; the others are unk_XX. "(name from the
 * setter)" marks a name taken from the function that writes it. File
 * references are src/main/ files unless they name another directory.
 *
 * Where instances live:
 * - UnitActor + 0x1c (include/unit_actor.h, bytes 0x1c-0x6f there; instance
 *   offset = actor offset - 0x1c): SpriteInstance_Init(&actor->instance)
 *   (UnitActor_GetOrCreate.c:46), UnitActor_GetRenderInstanceByUnit.c:9
 *   returns actor + 0x1c, UnitActor_CopyRenderInstance.c copies the 0x54
 *   bytes. UnitActor reaches them both as `instance` and through its own
 *   older field names (an anonymous union in unit_actor.h).
 * - UnitActorManager + 0x25ac: 5 projection instances, 0x1a4 bytes
 *   (UnitActor_GetOrCreate.c:54-61, UnitActor_IsPolygonIdInUse.c:21-28).
 * - UnitActorAfterimage snapshot arrays, 0x54-byte stride from +0x1c
 *   (BattleScriptNative_CreateUnitActorAfterimages.c:19-20,
 *   UnitActorAfterimage_AcquireInstance.c:10,25).
 * - Battle render copies: node + 0x10 (BattleVisual_CreateActorRenderCopies.c:4,39).
 * - Auction sprite contexts: AuctionSpriteContext.instance, +0x3c (auction_state.h;
 *   ov004/AuctionSpriteRuntime.c:90-103, ov004/Auction_ProcessSpriteAnimationCommand.c:56-57).
 * - Party menu unit sprite entries: entry + 4 (ov011/MenuUnitListRuntime.c:43,328,333).
 *
 * Getter prototypes stay in each source: their parameter and return types
 * differ from file to file and are part of the matched code.
 */

#define SPRITE_INSTANCE_SIZE 0x54
#define SPRITE_INSTANCE_PIECE_DEPTH_COUNT 4

/* flags (0x10) bits with proven effects; others are described at the field. */
#define SPRITE_INSTANCE_FLAG_VISIBLE 0x1                    /* SpriteAnim_Draw.c:43-44 skips the instance when clear; set SpriteInstance_Init.c:9, SpriteInstance_InitForProjection.c:16 */
#define SPRITE_INSTANCE_FLAG_TILE_VERTEX_COLOR 0x2000000    /* = map tile flag 0x2000 (UnitActor_UpdateInstanceTileVertexColorMode.c:6-7); replaces draw flag 0x2000000 (SpriteAnim_Draw.c:45-46), which makes all four vertex colors the color's red channel as grey (SpriteAnimLayer_Draw.c:60-69) (name from the callback) */

/* depthScalingFlags (0x3f) bits */
#define SPRITE_INSTANCE_DEPTH_SCALING_DISABLED 0x1          /* set when SpriteInstance_SetDepthScalingEnabled(.., 0) (SpriteInstance_SetDepthScalingEnabled.c:6-8); turns off depth scaling (SpriteAnim_Draw.c:41-42,71-73) */

/*
 * Three halfwords read and written as one vector: copied whole
 * (SpriteInstance_UpdateProjectedPosition.c:44) and passed to
 * Map_ProjectWorldPositionVector (SpriteInstance_UpdateProjectedPosition.c:68).
 * In world space y is the height (Map_GetSurfaceHeightAtWorldPosition(x, z),
 * SpriteInstance_UpdateProjectedPosition.c:45,64).
 */
typedef struct SpriteInstanceVec3 {
    union {
        struct {
            s16 x;
            s16 y;
            s16 z;
        };
        s16 components[3];
    };
} SpriteInstanceVec3;
SYSTEM_DATA_ASSERT_SIZE(SpriteInstanceVec3, 6);

typedef struct SpriteInstance {
    struct SpriteInstance *next;    /* 0x00 list link: SpriteAnim_UpdateInstancePositions.c:12, SpriteAnim_Draw.c:90, List_Prepend.c:11 */
    struct SpriteInstance *prev;    /* 0x04 list link: List_Remove.c:10-21; cleared on copy (UnitActor_CopyRenderInstance.c:9, UnitActorAfterimage_Update.c:60) */
    u32 unk_08;                     /* 0x08 cleared on copy with the links (UnitActor_CopyRenderInstance.c:7, UnitActorAfterimage_Update.c:57); no other access seen */
    void *key;                      /* 0x0c list key (List_FindByKey.c:13) = the instance itself: UnitActor_CopyRenderInstance.c:6, UnitActorAfterimage_Update.c:56, UnitActor_GetOrCreate.c:49,60; 0 = free afterimage slot (UnitActorAfterimage_AcquireInstance.c:15) */
    u32 flags;                      /* 0x10 SPRITE_INSTANCE_FLAG_*; SpriteInstance_UpdateFlags.c:6-10; bits 0xe00006 xor into the draw flags (SpriteAnim_Draw.c:45); 0x1000000 set on afterimage copies (UnitActorAfterimage_Update.c:58), no reader seen */
    union {
        SpriteInstanceVec3 worldPosition; /* 0x14 SpriteInstance_UpdateProjectedPosition.c:44,68 */
        struct {
            s16 worldX;             /* 0x14 read signed: SpriteAnim_CompareProjectedDepth.c:17, UnitActor_GetEffectiveTilePosition.c:7 (x / 32 = tile x) */
            s16 worldHeight;        /* 0x16 compared with the surface height (SpriteInstance_UpdateProjectedPosition.c:46,65) */
            s16 worldZ;             /* 0x18 SpriteAnim_CompareProjectedDepth.c:17, UnitActor_GetEffectiveTilePosition.c:8 (z / 32 = tile y) */
        };
        struct {                    /* 0x14 the same halfwords read unsigned (ldrh) through the embedding actor (UnitActorManager_UpdateProjectionCopies.c:23-24, unit_actor.h worldXBits); written by SpriteInstance_SetWorldPosition.c:6-8 */
            u16 worldXBits;
            u16 worldHeightBits;
            u16 worldZBits;
        };
    };
    SpriteInstanceVec3 previousWorldPosition; /* 0x1a world position of the last projection: compared SpriteInstance_UpdateProjectedPosition.c:25, stored :91-93; -1 forces a new one (SpriteInstance_InitForProjection.c:13-15, UnitActor_SetTileVertexColorUpdatesEnabled.c:13-15) */
    union {
        SpriteInstanceVec3 projectedPosition; /* 0x20 Map_ProjectWorldPositionVector output (SpriteInstance_UpdateProjectedPosition.c:68,77); copied whole by SpriteAnim_Draw.c:63 */
        struct {
            s16 projectedX;         /* 0x20 -0x1000 at init (SpriteInstance_Init.c:14); + xOffset (SpriteAnim_Draw.c:64) */
            s16 projectedY;         /* 0x22 -0x1000 at init (SpriteInstance_Init.c:15); + yOffset (SpriteAnim_Draw.c:65) */
            s16 projectedZ;         /* 0x24 depth: sort key read signed (SpriteAnim_CompareProjectedDepth.c:15-23); + depthOffset (SpriteAnim_Draw.c:67); 0xf80 (SpriteInstance_ForceProjectedDepthTo3968.c:5) */
        };
        struct {                    /* 0x20 the same halfwords read unsigned (UnitActor_GetEffectiveRenderPosition.c:7-8) */
            u16 projectedXBits;
            u16 projectedYBits;
            u16 projectedZBits;
        };
    };
    s16 pieceDepths[SPRITE_INSTANCE_PIECE_DEPTH_COUNT]; /* 0x26 projected depth of 4 corner offsets (SpriteInstance_UpdateProjectedPosition.c:81-87); per-piece depth in SpriteAnimLayer_Draw.c:195 via SpriteAnim_Draw.c:80 */
    u8 unk_2e[2];                   /* 0x2e no access seen */
    u32 scaleX;                     /* 0x30 G3_Scale x (SpriteAnim_Draw.c:79-80 -> SpriteAnimLayer_Draw.c:109); 0x1000 at init (SpriteInstance_Init.c:10); SpriteInstance_SetScale.c:6 */
    u32 scaleY;                     /* 0x34 G3_Scale y (same lines); SpriteInstance_SetScale.c:7 */
    s8 pivotX;                      /* 0x38 read signed (SpriteAnim_Draw.c:79); G3_Translate x around the rotation (SpriteAnimLayer_Draw.c:94-110) */
    s8 pivotY;                      /* 0x39 read signed (SpriteAnim_Draw.c:79); G3_Translate y (SpriteAnimLayer_Draw.c:95-110) */
    s8 xOffset;                     /* 0x3a added to projectedX at draw (SpriteAnim_Draw.c:64) */
    s8 yOffset;                     /* 0x3b added to projectedY at draw (SpriteAnim_Draw.c:65) */
    u16 rotation;                   /* 0x3c G3_RotZ angle (SpriteAnim_Draw.c:80 -> SpriteAnimLayer_Draw.c:96,107-108) */
    u8 alpha;                       /* 0x3e 0..0x1f (SpriteInstance_SetAlpha.c:6-9); 0 skips the draw (SpriteAnim_Draw.c:69-70) */
    u8 depthScalingFlags;           /* 0x3f SPRITE_INSTANCE_DEPTH_SCALING_DISABLED */
    s16 depthOffset;                /* 0x40 read signed (SpriteAnim_Draw.c:67,73); afterimage copies get -(count + 1) (UnitActorAfterimage_Update.c:62) */
    u16 cachedResourceId;           /* 0x42 animation resource id (animation + 0x148) of the last projection: compared SpriteInstance_UpdateProjectedPosition.c:26, stored :98 */
    u16 color;                      /* 0x44 SpriteInstance_SetColor.c:6; 0x7fff at init (SpriteInstance_Init.c:13); passed as the draw color (SpriteAnim_Draw.c:79) (name from the setter) */
    u8 unk_46[2];                   /* 0x46 no access seen */
    u32 polygonId;                  /* 0x48 first layer's polygon id (SpriteAnim_Draw.c:78); UnitActor_GetOrCreate.c:61, UnitActor_IsPolygonIdInUse.c:22-28, UnitActorAfterimage_Update.c:75 */
    s32 (*positionCallback)(struct SpriteInstance *instance, void *arg); /* 0x4c called before projecting: < 0 skips it, > 0 keeps projectedZ (SpriteInstance_UpdateProjectedPosition.c:29-38,95-96) */
    void *positionCallbackArg;      /* 0x50 second callback argument (SpriteInstance_UpdateProjectedPosition.c:30); = actor (UnitActor_SetTileVertexColorUpdatesEnabled.c:8) */
} SpriteInstance;
SYSTEM_DATA_ASSERT_SIZE(SpriteInstance, SPRITE_INSTANCE_SIZE);

#endif
