#ifndef FFTA2_SPRITE_RESOURCE_H
#define FFTA2_SPRITE_RESOURCE_H

#include "system_data.h"

/*
 * The sprite resource cache and the sprite anim manager. The battle context
 * holds one of each at +0x0000 and +0x3dec (battle_context.h), as does the
 * auction sprite system (AuctionSpriteSystem, auction_state.h); the party
 * menu overlay builds its own (src/ov011/MenuSpritesRuntime.c). Only the
 * fields the init functions and their readers name are typed; the rest
 * belongs to the SpriteResource_* and SpriteAnim* families. The resource
 * formats they load (cache keys, frame tables, UnitSst/UnitCg entries):
 * docs/formats/sprites.md.
 */

#define SPRITE_RESOURCE_CACHE_SIZE 0x3dec
#define SPRITE_ANIM_MANAGER_SIZE 0x5fcc

/* SpriteResource_InitCache clears 0x3dec bytes (SpriteResource_InitCache.c:6). */
typedef struct SpriteResourceCache {
    u8 unk_0000[0x3dc0];            /* 0x0000 */
    void *animationEntries;         /* 0x3dc0 list head: SpriteResource_FreeCache.c:22, SpriteResource_RequestAnimation.c:28 */
    void *graphicsEntries;          /* 0x3dc4 list head: SpriteResource_FreeCache.c:13-15, SpriteResource_ReleaseAnimation.c:49 */
    void *frameTableEntries;        /* 0x3dc8 list head: SpriteResource_ReleaseAnimation.c:33 */
    void *paletteEntries;           /* 0x3dcc list head: SpriteResource_ReleaseAnimation.c:27 */
    void *pendingLoads;             /* 0x3dd0 load requests, 0 = none pending: SpriteResource_UpdateLoads.c:73, */
                                    /*      SpriteResource_FreeCache.c:24, BattleScriptNative_WaitSpriteResourceRequests.c:10, */
                                    /*      SpriteAnim_TransferRenderState.c:65 */
    u32 animationTable;             /* 0x3dd4 decoded NaUnitAnimTable.bin buffer: SpriteResource_DecodeAnimationTable.c:6-7, */
                                    /*      SpriteResource_HasAnimationLayer.c:6-7, freed SpriteResource_FreeCache.c:11 */
    s32 (*allocPrimaryBuffer)(u32 size);  /* 0x3dd8 SpriteResource_InitCache.c:7; the battle passes Mem_TryAllocHeap6 */
                                    /*      (BattleContextRuntime.c:175, Mem_TryAllocHeap6.c:27); SpriteResource_AllocBuffer.c:4 */
    s32 (*allocFallbackBuffer)(s32 size); /* 0x3ddc SpriteResource_InitCache.c:8; Mem_AllocHeap5 (Mem_AllocHeap5.c:5); */
                                    /*      SpriteResource_AllocBuffer.c:6 calls it when the primary fails */
    s32 (*allocReadBuffer)(s32 size); /* 0x3de0 SpriteResource_InitCache.c:9; Mem_AllocHeap5Tail (Mem_AllocHeap5Tail.c:26) */
    u32 cgArchiveIndex;             /* 0x3de4 UnitCg.rom_idx: SpriteResource_InitCache.c:10 */
    u32 sstArchiveIndex;            /* 0x3de8 UnitSst.rom_idx: SpriteResource_InitCache.c:11 */
} SpriteResourceCache;
SYSTEM_DATA_ASSERT_SIZE(SpriteResourceCache, SPRITE_RESOURCE_CACHE_SIZE);

/*
 * The sprite animation: one playing animation of one sprite resource, with
 * up to four layers, and the list of sprite instances that draw it.
 * SpriteAnimManager holds a pool of SPRITE_ANIMATION_POOL_COUNT of them at
 * +0 (SpriteAnim_FindFree.c:9,14; SpriteAnim_Create.c:18-19 clears the slot,
 * SpriteAnim_Release.c:20 clears it again). Unit actors reach theirs through
 * an animation cache entry (unit_actor.h UnitActorAnimationCacheEntry);
 * the auction and party menu overlays keep their own pointers.
 *
 * The four layer records start at +0x30 and end at the layer count:
 * SpriteAnim_Update.c:76 passes &layers[layer] (animation + 0x30 + layer *
 * 0x44) to SpriteAnimLayer_Update, SpriteAnim_QueueTextureUploads.c:12 passes
 * the same address to SpriteAnimLayer_QueueTextureUpload, and 0x30 + 4 * 0x44
 * = 0x140 (layerCount). The raw +0x58..+0x66 offsets in the UnitActor_*
 * setters are layer fields +0x28..+0x36 of record `layer * 0x44` from there;
 * SpriteAnim_SetDirection.c:24-30 stores the same fields through that byte
 * offset from layers.
 *
 * Every field below is one that code reaches through a pointer proven to be
 * an animation (a SpriteAnim_* parameter or result, a cache entry's +0x10, a
 * node of SpriteAnimManager.activeAnimations). File references are src/main/
 * files unless they name another directory.
 */

#define SPRITE_ANIMATION_SIZE 0x154
#define SPRITE_ANIMATION_POOL_COUNT 0x48       /* SpriteAnim_FindFree.c:14; 0x48 * 0x154 = 0x5fa0 */
#define SPRITE_ANIMATION_LAYER_SIZE 0x44
#define SPRITE_ANIMATION_LAYER_COUNT 4         /* loops bounded by 4: SpriteAnim_Create.c:39,56, SpriteAnim_Release.c:19 */
#define SPRITE_ANIMATION_DIRECTION_BANK_COUNT 2 /* SpriteAnim_Create.c:42; bank = direction & 1 (SpriteAnim_ResolveDirectionBank.c:7) */
#define SPRITE_ANIMATION_NO_LAYER (-1)         /* directionLayerEntries value: the resource has no such layer (SpriteAnim_Create.c:32-35) */

/* flags (0x144) bits with proven effects; others are described at the field. */
#define SPRITE_ANIMATION_FLAG_ENABLED 0x1            /* 0x8001 at create (SpriteAnim_Create.c:20); needed to draw (SpriteAnim_IsDrawable.c:6) and to step (SpriteAnim_Update.c:61); cleared on the source by SpriteAnim_TransferRenderState.c:75 */
#define SPRITE_ANIMATION_FLAG_SINGLE_PIECE 0x40      /* UnitActor_UpdateSinglePieceDrawMode.c:12,17; draw flag, cleared for layers > 0 (SpriteAnim_Draw.c:61) (name from the setter) */
#define SPRITE_ANIMATION_FLAG_FINISHED 0x80          /* set when every layer reached its end (SpriteAnim_Update.c:90); SpriteAnim_IsFinished.c:5 */
#define SPRITE_ANIMATION_FLAG_FRAME_LOADED 0x100     /* set when layer 0 loaded new frame graphics (SpriteAnim_Update.c:82-83) */
#define SPRITE_ANIMATION_FLAG_PAUSED 0x200           /* SpriteAnim_SetPaused.c:5-7, SpriteAnim_IsPaused.c:5; stops the layer clocks (SpriteAnimLayer_Update.c:82) */
#define SPRITE_ANIMATION_FLAG_LOOPING 0x400          /* SpriteAnim_IsLooping.c:5; wraps the command index (SpriteAnimLayer_Update.c:89,99, SpriteAnim_CollectLayerEvents.c:35) */
#define SPRITE_ANIMATION_FLAG_RESOURCES_READY 0x1000 /* every layer entry found (SpriteAnim_Update.c:30,59); SpriteAnim_AreResourcesReady.c:5; cleared SpriteAnim_RequestLayerResourceChange.c:44 */
#define SPRITE_ANIMATION_FLAG_IN_USE 0x8000          /* pool slot taken (SpriteAnim_FindFree.c:9, SpriteAnim_Create.c:20) */
#define SPRITE_ANIMATION_FLAG_LAYER_PALETTES 0x10000 /* layers > 0 draw with their own palette (SpriteAnim_Draw.c:59-60); SpriteAnim_SetSecondaryLayerPaletteLoadingEnabled.c:5-7, UnitActor_ForceLayerPalettes.c:8-10 */
#define SPRITE_ANIMATION_FLAG_NO_PALETTE_UPDATES 0x20000 /* SpriteAnim_ArePaletteUpdatesEnabled.c:5, SpriteAnim_SetPaletteUpdatesEnabled.c:9-11; skips the palette upload (SpriteAnimLayer_Update.c:205) */
#define SPRITE_ANIMATION_FLAG_FOG 0x40000            /* SpriteAnim_SetFogEnabled.c:7-9 (name from the setter) */
#define SPRITE_ANIMATION_FLAG_PIECE_DEPTH 0x80000    /* per-piece depth for layer 0 (SpriteAnim_Draw.c:35,77); SpriteInstance_UpdateProjectedPosition.c:22; set UnitActor_LoadAnimation.c:24 */
#define SPRITE_ANIMATION_FLAG_SHARED 0x100000        /* shared between actors (UnitActor_LoadAnimationCacheEntry.c:140, UnitActorManager_FindSharedAnimationByKey.c:17); uses the range pools (SpriteAnim_ReleaseLayer.c:108-111, SpriteAnimLayer_Update.c:137); blocks SpriteAnim_TransferRenderState.c:15-16 */
#define SPRITE_ANIMATION_FLAG_DOUBLE_STEP 0x4000000  /* UnitActor_SetDoubleAnimationStepEnabled.c:8-10; tested with 0xc000000 (SpriteAnim_Update.c:73) (name from the setter) */
#define SPRITE_ANIMATION_FLAG_ALTERNATE_FRAME_STEP 0x8000000 /* UnitActor_SetAlternateFrameAnimationStepEnabled.c:8-10; with STEP_PARITY skips the step (SpriteAnim_Update.c:62) (name from the setter) */
#define SPRITE_ANIMATION_FLAG_STEP_PARITY 0x10000000 /* toggled every SpriteAnim_Update (SpriteAnim_Update.c:92); cleared when entries load (:59) */
#define SPRITE_ANIMATION_FLAG_SHARED_LAYER_KEY 0x20000000 /* layers > 0 use resource layer 1's key (SpriteAnim_Update.c:39-40, SpriteAnim_ReleaseLayer.c:59-60); UnitActor_RequestCachedAnimationLayerChange.c:20-24 */
#define SPRITE_ANIMATION_FLAG_NO_REUSE_TEXTURE_UPLOAD 0x40000000 /* UnitActor_SetTextureUploadOnReuseSuppressed.c:10-12; skips the texture upload (SpriteAnimLayer_Update.c:153) (name from the setter) */

/* layerFlags (layer 0x36) bits */
#define SPRITE_ANIMATION_LAYER_FLAG_PAUSED 0x1            /* SpriteAnim_SetLayerPaused.c:6-8; stops the layer clock (SpriteAnimLayer_Update.c:82) */
#define SPRITE_ANIMATION_LAYER_FLAG_OWN_PALETTE 0x2       /* draw and upload the layer's own palette (SpriteAnim_Draw.c:59, SpriteAnimLayer_Update.c:172,200); set UnitActor_SetCachedAnimationLayerItemPaletteOffset.c:16 */
#define SPRITE_ANIMATION_LAYER_FLAG_HIDDEN 0x4            /* SpriteAnimLayer_Draw.c:48 skips the layer; UnitActor_SetCachedAnimationLayerVisible.c:13-16 */
#define SPRITE_ANIMATION_LAYER_FLAG_NO_RESOURCE_UPDATES 0x8 /* SpriteAnimLayer_Update.c:108; UnitActor_UpdateAnimationLayerResourceSuppression.c:13-16; cleared SpriteAnim_SetDirection.c:27 */
#define SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING 0x10   /* set when a transfer did not fit or failed (SpriteAnimLayer_Update.c:131,155, SpriteAnimLayer_QueueTextureUpload.c:13); holds the clock (SpriteAnimLayer_Update.c:80) */
#define SPRITE_ANIMATION_LAYER_FLAG_NO_PALETTE_UPLOADS 0x20 /* SpriteAnim_SetLayerPaletteUploadsSuppressed.c:6-8; SpriteAnimLayer_Update.c:177 */

struct SpriteInstance;

/*
 * A VRAM range owned by a layer: address from the allocator, the source data
 * uploaded to it (0 = nothing owned) and its size. Copied whole between
 * animations (SpriteAnim_TransferRenderState.c:37-38).
 */
typedef struct SpriteAnimationLayerRange {
    u32 address;                    /* +0 allocator result (SpriteAnimLayer_Update.c:144-147,193-195); freed by address (SpriteAnim_TransferRenderState.c:29,33) */
    u32 source;                     /* +4 0 = range not held (SpriteAnim_TransferRenderState.c:28-34, SpriteAnim_ReleaseLayer.c:107,116) */
    u32 byteCount;                  /* +8 SpriteAnimLayer_Update.c:135,151,184,198 */
} SpriteAnimationLayerRange;

typedef struct SpriteAnimationLayer {
    void *animationEntry;           /* 0x00 resource animation entry (commands at +0x10, frame table entry at +0x18, resource id at +0x1c: SpriteAnimLayer_Update.c:33-39, SpriteAnim_CompactResourceBuffers.c:4); SpriteAnim_SetDirection.c:21, SpriteAnim_Update.c:49 */
    u8 *pieceTable;                 /* 0x04 SpriteAnimLayer_Update.c:163, SpriteAnim_CompactResourceBuffers.c:85, SpriteAnimLayer_Draw.c:49 */
    u8 *currentCommand;             /* 0x08 16-byte command: SpriteAnim_TrySetFrame.c:27, SpriteAnimLayer_Update.c:71-94, SpriteAnim_GetPaletteData.c:19,22; layer 0's read by UnitActor_DrawGroundEffects.c:122-129 */
    u8 *graphicsRequest;            /* 0x0c pending frame graphics load (SpriteAnimLayer_Update.c:113,120-124); cleared when it completes (SpriteAnim_OnFrameGraphicsLoaded.c:22), freed SpriteAnim_TransferRenderState.c:63-67 */
    union {
        SpriteAnimationLayerRange textureRange; /* 0x10 SpriteAnim_TransferRenderState.c:37 */
        struct {
            u32 textureAddress;     /* 0x10 SpriteAnimLayer_QueueTextureUpload.c:10, SpriteAnimLayer_Draw.c:146; freed SpriteAnim_ReleaseLayer.c:109-111 */
            u32 textureSource;      /* 0x14 graphics data uploaded (SpriteAnimLayer_Update.c:152); SpriteAnimLayer_QueueTextureUpload.c:7, SpriteAnim_CompactResourceBuffers.c:86-89 */
            u32 textureByteCount;   /* 0x18 SpriteAnimLayer_QueueTextureUpload.c:10, SpriteAnimLayer_Update.c:151 */
        };
    };
    union {
        SpriteAnimationLayerRange paletteRange; /* 0x1c SpriteAnim_TransferRenderState.c:38 */
        struct {
            u32 paletteAddress;     /* 0x1c drawn with (SpriteAnim_Draw.c:54,60); SpriteAnim_GetPaletteAddress.c:5, SpriteAnim_SetLayerPaletteAddress.c:7-9, UnitActorManager_UpdateProjectionCopies.c:35 */
            u32 paletteSource;      /* 0x20 SpriteAnimLayer_Update.c:201-203; SpriteAnim_SetPaletteOverrideBuffer.c:14-16, SpriteAnim_SetLayerPaletteAddress.c:5-6 */
            u32 paletteByteCount;   /* 0x24 SpriteAnimLayer_Update.c:184,198 */
        };
    };
    u16 loadedGraphicsId;           /* 0x28 frame graphics id now in VRAM, 0xffff = none (SpriteAnimLayer_Update.c:111,165; SpriteAnim_TrySetFrame.c:26, SpriteAnim_Create.c:46) */
    u8 loadedPaletteIndex;          /* 0x2a palette index now in VRAM, 0xff = none (SpriteAnimLayer_Update.c:178,218; SpriteAnim_InvalidatePaletteUploads.c:9, SpriteAnim_Create.c:47) */
    u8 paletteIndexOffset;          /* 0x2b added to the palette index (SpriteAnimLayer_Update.c:129,203; SpriteAnim_GetPaletteData.c:22); SpriteAnim_SetLayerPaletteOffset.c:5, UnitActor_UpdateAnimationPaletteOffset.c:22-23, UnitActor_UpdateItemVisual.c:10 (layer 1) */
    u16 overrideResourceId;         /* 0x2c 0xffff = use the animation's (SpriteAnim_GetLayerResourceIds.c:6-11; SpriteAnim_Create.c:49, SpriteAnim_ReleaseLayer.c:106); SpriteAnim_RequestLayerResourceChange.c:25,96,111 */
    u16 overrideAnimationId;        /* 0x2e SpriteAnim_GetLayerResourceIds.c:14, SpriteAnim_RequestLayerResourceChange.c:97,112 */
    s8 nextCommandIndex;            /* 0x30 read signed (SpriteAnim_TrySetFrame.c:18, SpriteAnimLayer_Update.c:76,92-104, SpriteAnim_CompactResourceBuffers.c:77, UnitActor_DrawGroundEffects.c:75); also stored by (SpriteAnim_TransferRenderState.c:62, SpriteAnim_RequestLayerResourceChange.c:113) */
    s8 currentCommandIndex;         /* 0x31 SpriteAnimLayer_Update.c:73,90-92, SpriteAnim_TrySetFrame.c:24; layer 0's read signed by UnitActor_ProcessCommandQueue.c:97 */
    s16 commandElapsed;             /* 0x32 frames into the current command, read signed (SpriteAnimLayer_Update.c:70,83-95, SpriteAnim_CollectLayerEvents.c:18, SpriteAnim_CompactResourceBuffers.c:77); also stored by (SpriteAnim_TrySetFrame.c:30, SpriteAnim_TransferRenderState.c:61, SpriteAnim_RequestLayerResourceChange.c:114) */
    s16 commandDuration;            /* 0x34 the command's duration (SpriteAnimLayer_Update.c:96); read signed as commandElapsed; also stored by (SpriteAnim_TrySetFrame.c:29, SpriteAnim_TransferRenderState.c:60, SpriteAnim_RequestLayerResourceChange.c:115) */
    u16 layerFlags;                 /* 0x36 SPRITE_ANIMATION_LAYER_FLAG_* */
    u16 paletteIndex;               /* 0x38 from commands 1 and 5 (SpriteAnimLayer_Update.c:168-171) */
    u8 unk_3a[2];                   /* 0x3a no access seen */
    s32 (*paletteUploadCallback)(u32, u32, u32, u32, u32); /* 0x3c replaces TransferQueue_PushPriority when set (SpriteAnimLayer_Update.c:206-212); no writer seen */
    u32 paletteUploadArgument;      /* 0x40 its fifth argument (SpriteAnimLayer_Update.c:207) */
} SpriteAnimationLayer;
SYSTEM_DATA_ASSERT_SIZE(SpriteAnimationLayer, SPRITE_ANIMATION_LAYER_SIZE);

typedef struct SpriteAnimation {
    struct SpriteAnimation *next;   /* 0x00 SpriteAnimManager.activeAnimations link: SpriteAnim_UpdateAll.c:15, SpriteAnim_OnFrameGraphicsLoaded.c:25 */
    struct SpriteAnimation *prev;   /* 0x04 list link: List_Remove.c:10-21 via SpriteAnim_Release.c:12 */
    s32 referenceCount;             /* 0x08 +1 at create (SpriteAnim_Create.c:24) and per sharer (UnitActor_LoadAnimationCacheEntry.c:135); released at <= 0 (SpriteAnim_Release.c:10-11) */
    u32 cacheKey;                   /* 0x0c animationId | resourceId << 16 (SpriteAnim_Create.c:23); list key (UnitActor_FindAnimationListNodeByKey.c:9) */
    s32 directionLayerEntries[SPRITE_ANIMATION_DIRECTION_BANK_COUNT][SPRITE_ANIMATION_LAYER_COUNT]; /* 0x10 per bank and resource layer: SPRITE_ANIMATION_NO_LAYER, 0 = entry not found yet, else the entry (SpriteAnim_Create.c:32-35, SpriteAnim_Update.c:35-47, SpriteAnim_ReleaseLayer.c:55-66, SpriteAnim_ResolveDirectionBank.c:7-13, SpriteAnim_HasDirectionBankLayers.c:4-8); u32 views and locals compare with 0xffffffff only (SpriteAnim_Update.c:24,36, SpriteAnim_ReleaseLayer.c:56) */
    SpriteAnimationLayer layers[SPRITE_ANIMATION_LAYER_COUNT]; /* 0x30 see above; SpriteAnim_Draw.c:79, SpriteAnim_TransferRenderState.c:20-21, SpriteAnim_RequestLayerResourceChange.c:25 */
    s16 layerCount;                 /* 0x140 layers in use: rebuilt by SpriteAnim_SetDirection.c:15,31; SpriteAnim_Draw.c:88, SpriteAnim_QueueTextureUploads.c:17, SpriteAnim_RequestLayerResourceChange.c:119-120 */
    u8 displayDirection;            /* 0x142 direction drawn: > 1 flips X (SpriteAnim_Draw.c:32-33), UnitActor_DrawGroundEffects.c:83,140; follows direction when layer 0 loads a frame (SpriteAnim_Update.c:82-84) or SpriteAnim_TrySetFrame.c:18-21 runs; UnitActor_ApplyAnimationDirection.c:13, UnitActor_GetDirection.c:10, ov004/Auction_ProcessSpriteAnimationCommand.c:20,43 */
    u8 direction;                   /* 0x143 requested direction: SpriteAnim_SetDirection.c:36-38; its bank picks the layer entries (SpriteAnim_Update.c:29); SpriteAnim_SetFrame.c:7, UnitActor_IsAnimationDirectionCompatible.c:12 */
    u32 flags;                      /* 0x144 SPRITE_ANIMATION_FLAG_*; low bits seed the draw flags (SpriteAnim_Draw.c:29-36); 0x2000 cleared SpriteAnim_InvalidatePaletteUploads.c:13; 0x800 passed to SpriteAnimLayer_Update (SpriteAnim_Update.c:76) */
    u16 resourceId;                 /* 0x148 SpriteAnim_Create.c:21; SpriteAnim_Draw.c:47, SpriteInstance_UpdateProjectedPosition.c:26,40,99 */
    u16 animationId;                /* 0x14a SpriteAnim_Create.c:22; SpriteAnim_GetLayerResourceIds.c:10, SpriteAnim_ReleaseLayer.c:82, UnitActor_GetAnimationIdOrNone.c:8 */
    u32 paletteOverride;            /* 0x14c palette data used for layer 0 (SpriteAnim_Update.c:77); SpriteAnim_SetPaletteOverrideBuffer.c:10, UnitActor_BindPaletteOverride.c:10, SpriteAnim_TintPaletteOverride.c:12 */
    struct SpriteInstance *instances; /* 0x150 instances drawn (SpriteAnim_Draw.c:30,90-92); SpriteAnim_AttachInstance.c:7, SpriteAnim_DetachInstance.c:7; 0 = not drawable (SpriteAnim_IsDrawable.c:5); moved by SpriteAnim_TransferRenderState.c:18-19 */
} SpriteAnimation;
SYSTEM_DATA_ASSERT_SIZE(SpriteAnimation, SPRITE_ANIMATION_SIZE);

/* SpriteAnim_InitManager clears 0x5fcc bytes (SpriteAnim_InitManager.c:10-17). */
typedef struct SpriteAnimManager {
    SpriteAnimation animations[SPRITE_ANIMATION_POOL_COUNT]; /* 0x0000 pool: SpriteAnim_FindFree.c:4-14 (SpriteAnim_Create.c:18 passes it) */
    SpriteResourceCache *resourceCache; /* 0x5fa0 SpriteAnim_InitManager.c:11 */
    void *activeAnimations;         /* 0x5fa4 list head: SpriteAnim_DrawAll.c:26, SpriteAnim_UpdateAll.c:11 */
    u32 managerFlags;               /* 0x5fa8 SpriteAnim_DrawAll.c:19; bit1 unsorted sprite position callback */
                                    /*      (BattleScriptNative_SetUnsortedSpritePositionCallbackFlag.c:10-12), */
                                    /*      bit3 SpriteAnim_SetUnsortedDrawEnabled.c:6-8 */
    void *texturePool;              /* 0x5fac RangePool_Create result: SpriteAnim_InitManager.c:12, */
                                    /*      Battle_SetUnusedMapGraphicsRangeBounds.c:10-11 */
    void *palettePool;              /* 0x5fb0 RangePool_Create result: SpriteAnim_InitManager.c:13, */
                                    /*      Battle_SetUnusedMapGraphicsRangeBounds.c:13-14 */
    u32 positionUpdateCallback;     /* 0x5fb4 SpriteAnim_DrawAll.c:29, :39 */
    s32 (*allocTexture)(s32 size);  /* 0x5fb8 TextureHeap_AllocPreferExactFit (SpriteAnim_InitManager.c:14, */
                                    /*      TextureHeap_AllocPreferExactFit.c:4); called SpriteAnimLayer_Update.c:147 */
    s32 (*allocPalette)(s32 size);  /* 0x5fbc PaletteHeap_AllocPreferExactFit (SpriteAnim_InitManager.c:15, */
                                    /*      PaletteHeap_AllocPreferExactFit.c:4); called SpriteAnimLayer_Update.c:195 */
    u32 (*freeTexture)(void *address); /* 0x5fc0 TextureHeap_Free (SpriteAnim_InitManager.c:16, TextureHeap_Free.c:11); */
                                    /*      called SpriteAnim_ReleaseLayer.c:109 */
    u32 (*freePalette)(void *address); /* 0x5fc4 PaletteHeap_Free (SpriteAnim_InitManager.c:17, PaletteHeap_Free.c:11); */
                                    /*      called SpriteAnim_ReleaseLayer.c:118 */
    s32 depthOffset;                /* 0x5fc8 SpriteAnim_DrawAll.c:29, Battle_SetSpriteDepthOffset.c:5 */
} SpriteAnimManager;
SYSTEM_DATA_ASSERT_SIZE(SpriteAnimManager, SPRITE_ANIM_MANAGER_SIZE);

struct SpriteInstanceVec3;
s32 SpriteAnimLayer_Draw(SpriteAnimationLayer *layer, s32 paletteAddress, s32 polygonId,
    struct SpriteInstanceVec3 *projectedPosition, u32 flags, u16 color, u8 alpha,
    s32 pivotX, s32 pivotY, s32 scaleX, s32 scaleY, u16 rotationAngle,
    s32 usePieceDepth, s16 *pieceDepths, s32 depthOffset, s32 scaleZ);

#endif
