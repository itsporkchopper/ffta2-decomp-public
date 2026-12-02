#ifndef FFTA2_EFX_NODE_H
#define FFTA2_EFX_NODE_H

#include "types.h"
#include "assert_size.h"
#include "efx_curve.h"
#include "efx_element.h"

/*
 * The effect node instance (EfxNode) and the node resource record it plays
 * (EfxNodeResource, docs/formats/efx.md "Node record (0x800)"). The curve
 * descriptors the record is built from are in efx_curve.h. File references
 * are src/main/ files unless a path is given.
 *
 * This header includes efx_element.h and not the other way round: a node
 * holds EfxElementVec4 / EfxElementMatrix / EfxElementRgba by value and
 * points at its EfxElement pool, while an element only needs a pointer back
 * to its node (EfxElement.node, a struct EfxNode * declared there).
 *
 * A field is named only where a cited line shows what the code does with it;
 * the others are unk_XX. The element resource (node +0xf0) is an
 * EfxElementResource (efx_element_resource.h), the same pointer the node's
 * elements copy into EfxElement.elementResource.
 */

/* ------------------------------------------------------------------------ */
/* Node resource (docs/formats/efx.md "Node record (0x800)")                 */
/* ------------------------------------------------------------------------ */

/*
 * Storage: a 0x800 chunk's record, copied whole into a Mem_AllocByCategory
 * block of payloadBytes (EfxNodeResource_Copy.c:12-14,
 * EfxNodeResource_Allocate.c:24) or bound in place (EfxNodeResource_Bind.c:9-12),
 * then relocated by emitter kind (EfxNodeResource_RelocateByKind.c:16-25).
 * Its pointer lives in the 128-slot node table (EfxNodeResource_InitTable.c:9,
 * EfxNodeResource_Allocate.c:28,33), in node +0xec (EfxNode_Initialize.c:94)
 * and in element +0x0c (EfxElement_InitializeCommonState.c:23).
 *
 * The allocation is the chunk's payload size, so no record size is in the
 * code. Each struct below is sized to the end its relocator returns, which
 * is the end of the bytes any reader touches: EfxNodeResource is the part
 * every kind shares (EfxNodeResource_RelocateCommonTables.c:26), and each
 * emitter kind with extra curves has its own record, EfxNodeResource then
 * the kind's tail from 0x27c. In the ROM each record is that end rounded up
 * to 16 (0x280, 0x320, 0x340, 0x320, 0x330, 0x310; docs/formats/efx.md).
 */

#define EFX_NODE_RESOURCE_TABLE_SLOTS 0x80  /* EfxNodeResource_InitTable.c:9 (0x200 bytes); EfxNodeResource_Allocate.c:33; EfxNodeResource_ClearTable.c:18 */
#define EFX_NODE_ACTIVATION_SLOT_COUNT 8     /* EfxNode_ProcessActivationSlots.c:43; EfxCommand_EnsureNodeTransformTree.c:22 */

/* emitterKind (0x222) values: EfxNode_EvaluateEmissionState.c:18-33, EfxNodeResource_RelocateByKind.c:17-25 */
#define EFX_NODE_EMITTER_NONE 0
#define EFX_NODE_EMITTER_SINGLE_DIRECTION 1
#define EFX_NODE_EMITTER_PLANAR_RADIAL 2
#define EFX_NODE_EMITTER_SPATIAL_RADIAL 3
#define EFX_NODE_EMITTER_BOX 4
#define EFX_NODE_EMITTER_CYLINDRICAL 5
#define EFX_NODE_EMITTER_RANDOM_ANGLE_RADIAL 6
#define EFX_NODE_EMITTER_DISCRETE_RADIAL 7
#define EFX_NODE_EMITTER_POINT_TABLE 8

typedef struct EfxNodeResource {
    EfxCurve emissionCount;          /* 0x000 lin: elements per emission (EfxNode_Update.c:95; EfxNode_ActivateFromResources.c:34) */
    EfxCurve emissionInterval;       /* 0x010 lin: ticks between emissions (EfxNode_Update.c:93); a child's repeat interval (EfxNode_ProcessActivationSlots.c:27) */
    EfxCurve elementLifetime;        /* 0x020 lin: element ticks, 0 = no limit (EfxElement_InitializeCommonState.c:107) */
    EfxCurve elementMotionValue0;    /* 0x030 chan: node +0xe0 (EfxNode_EmitElement.c:56) */
    EfxCurve elementMotionValue1;    /* 0x040 chan: node +0xe4 (EfxNode_EmitElement.c:57) */
    EfxCurve elementMotionValue2;    /* 0x050 chan: node +0xe8 (EfxNode_EmitElement.c:58) */
    EfxCurve emissionSpeed;          /* 0x060 chan: length of the emission vector (EfxNode_EvaluateSingleDirectionEmission.c:30,57; EfxNode_EvaluateBoxEmission.c:45) */
    EfxCurveVector emissionPosition; /* 0x070 offset added to the emitted position (EfxNode_EvaluateSingleDirectionEmission.c:28; EfxNode_EvaluateBoxEmission.c:122-123); tracked by EfxNode_Update.c:47 */
    EfxCurveVector emissionRotation; /* 0x0a4 angles of the emission frame (EfxNode_EvaluateSingleDirectionEmission.c:31,35; EfxNode_EvaluateBoxEmission.c:38,126) */
    EfxCurveVector positionDeltaStep;       /* 0x0d8 node +0x8c (EfxNode_EmitElement.c:59-60) */
    EfxCurveVector positionDeltaStepChange; /* 0x10c node +0x9c (EfxNode_EmitElement.c:61-62) */
    EfxCurveVector baseRotation;     /* 0x140 node +0xac (EfxNode_EmitElement.c:63-64) */
    EfxCurveVector rotationStep;     /* 0x174 node +0xbc, or times the emission index into baseRotation (EfxNode_EmitElement.c:65-74) */
    EfxCurveVector baseScale;        /* 0x1a8 node +0xcc (EfxNode_EmitElement.c:76-77) */
    EfxCurveColor colorModulation;   /* 0x1dc node +0xdc (EfxNode_EmitElement.c:78-80) */
    u16 id;                          /* 0x220 node table slot, from the chunk header (EfxNodeResource_Bind.c:11; EfxNodeResource_Allocate.c:27); truncated to node +0x0f (EfxNode_Initialize.c:93) */
    u8 emitterKind;                  /* 0x222 EFX_NODE_EMITTER_* (EfxNodeResource_Bind.c:10; EfxNodeResource_Allocate.c:26; EfxNodeResource_RelocateByKind.c:16; EfxNode_EvaluateEmissionState.c:17) */
    u8 transformBindingMode;         /* 0x223 EfxNode_Update.c:48-64; EfxNodeResource_ApplyAttachmentTransform.c:15-44; EfxNode_EvaluateEmissionState.c:36-53; EfxNode_GetSourceTransformId.c:12-19; EfxCommand_EnsureNodeTransformTree.c:8; EfxNode_UpdateFilteredTransformElementsFixedStep.c:15 */
    u16 unk_224;                     /* 0x224 no reader found (docs/formats/efx.md) */
    u16 transformResourceId;         /* 0x226 0 = none (EfxNodeResource_ApplyAttachmentTransform.c:14; EfxNode_Update.c:52; EfxNode_GetSourceTransformId.c:19; EfxNode_EvaluateEmissionState.c:44; EfxCommand_EnsureNodeTransformTree.c:8-11) */
    u16 activationNodeIds[EFX_NODE_ACTIVATION_SLOT_COUNT];   /* 0x228 child node per slot (EfxNode_ProcessActivationSlots.c:27,39); walked for transforms (EfxCommand_EnsureNodeTransformTree.c:17-18) */
    u8 activationKinds[EFX_NODE_ACTIVATION_SLOT_COUNT];      /* 0x238 switch EfxNode_ProcessActivationSlots.c:15-38 */
    s16 activationThresholds[EFX_NODE_ACTIVATION_SLOT_COUNT]; /* 0x240 ticks, compared (u32) (EfxNode_ProcessActivationSlots.c:20,30) */
    u8 unk_250;                      /* 0x250 */
    u8 rotationOrder;                /* 0x251 Mtx_BuildFromRotation order (EfxNode_EvaluateSingleDirectionEmission.c:35; EfxNode_EvaluateBoxEmission.c:46) */
    u16 elementCapacity;             /* 0x252 element pool size (EfxNode_Initialize.c:92); 0 = never activates (EfxNode_ActivateFromResources.c:21) */
    u8 unk_254[0x10];                /* 0x254 */
    /* 0x264 modes: four 2-bit fields in one u8 unit (mwccarm allocates a whole u8 unit for them) */
    u8 elementOrderMode : 2;         /* 0x264 bits 0-1: 0 draw head to tail, else tail to head (EfxNode_DrawElements.c:11); 2 = new elements go to the tail half the time (EfxNode_EmitElement.c:42) */
    u8 rotationMode : 2;             /* 0x264 bits 2-3: emission frame from emissionRotation (0), composed (1), aligned to node +0x11c (2) (EfxNode_EvaluateBoxEmission.c:124-137; EfxNode_EvaluatePlanarRadialEmission.c:78-91); 2 also tracks the direction (EfxNode_Update.c:46; EfxNode_EmitElement.c:25) */
    u8 samplingMode : 2;             /* 0x264 bits 4-5: per emitter: box point selection (EfxNode_EvaluateBoxEmission.c:53), radius sampling (EfxNode_EvaluatePlanarRadialEmission.c:63), step selection (EfxNode_EvaluateDiscreteRadialEmission.c:66) */
    u8 basisMode : 2;                /* 0x264 bits 6-7: 3 = basis from node +0x11c (EfxNode_EvaluateBoxEmission.c:48-51; EfxNode_EvaluateSingleDirectionEmission.c:36-38); tracks the direction (EfxNode_Update.c:46; EfxNode_EmitElement.c:25) */
    /* 0x265 flags: bits 0-4 apply only when emitted from a source element (EfxNode_ApplySourceElementState.c:8-38) */
    u8 addSourcePositionAndSteps : 1;  /* 0x265 bit 0 EfxNode_ApplySourceElementState.c:9-18 */
    u8 applySourceMotionValues : 1;    /* 0x265 bit 1 EfxNode_ApplySourceElementState.c:20-23 */
    u8 addSourceRotationAndSteps : 1;  /* 0x265 bit 2 EfxNode_ApplySourceElementState.c:25-31 */
    u8 multiplySourceScale : 1;        /* 0x265 bit 3 EfxNode_ApplySourceElementState.c:33-36 */
    u8 multiplySourceColor : 1;        /* 0x265 bit 4 EfxNode_ApplySourceElementState.c:38 */
    u8 normalizeEmissionVector : 1;    /* 0x265 bit 5 normalise before scaling by emissionSpeed (EfxNode_EvaluateSingleDirectionEmission.c:49-55; EfxNode_EvaluateBoxEmission.c:142-148) */
    u8 verticalSamplingMode : 2;       /* 0x265 bits 6-7: box vertical origin (EfxNode_EvaluateBoxEmission.c:111-120), cylinder axial offset sampling (EfxNode_EvaluateCylindricalEmission.c:73-83) */
    u16 activationElementIds[EFX_NODE_ACTIVATION_SLOT_COUNT]; /* 0x266 element resource per slot (EfxNode_ProcessActivationSlots.c:39) */
    u8 rotationStepByEmissionIndex : 1; /* 0x276 bit 0 EfxNode_EmitElement.c:65-71 */
    u8 unk_276_1 : 7;                /* 0x276 bits 1-7 */
    u8 unk_277[5];                   /* 0x277 */
} EfxNodeResource;
SYSTEM_DATA_ASSERT_SIZE(EfxNodeResource, 0x27c); /* EfxNodeResource_RelocateCommonTables.c:26; kinds 0 and 1 end here (EfxNodeResource_RelocateByKind.c:17; EfxNodeResource_RelocateSingleDirectionEmissionTables.c:9) */

/* Kind 2, planar radial: EfxNodeResource_RelocatePlanarRadialEmissionTables.c:10-16. */
typedef struct EfxPlanarRadialNodeResource {
    EfxNodeResource base;            /* 0x000 */
    EfxCurve baseRadius;             /* 0x27c chan (EfxNode_EvaluatePlanarRadialEmission.c:39,72) */
    EfxCurve radius;                 /* 0x28c chan; samplingMode 0 takes a random value below it (EfxNode_EvaluatePlanarRadialEmission.c:40,63-72) */
    EfxCurve yRotationRange;         /* 0x29c chan, random y rotation (EfxNode_EvaluatePlanarRadialEmission.c:41,55-61) */
    EfxCurveVector radialRotation;   /* 0x2ac EfxNode_EvaluatePlanarRadialEmission.c:42,49 */
    EfxCurveVector scale;            /* 0x2e0 y forced to 0x1000 (EfxNode_EvaluatePlanarRadialEmission.c:46-50) */
} EfxPlanarRadialNodeResource;
SYSTEM_DATA_ASSERT_SIZE(EfxPlanarRadialNodeResource, 0x314); /* EfxNodeResource_RelocatePlanarRadialEmissionTables.c:16 */

/* Kind 3, spatial radial: EfxNodeResource_RelocateSpatialRadialEmissionTables.c:10-16. */
typedef struct EfxSpatialRadialNodeResource {
    EfxNodeResource base;            /* 0x000 */
    EfxCurve baseRadius;             /* 0x27c chan (EfxNode_EvaluateSpatialRadialEmission.c:39,69) */
    EfxCurve radius;                 /* 0x28c chan (EfxNode_EvaluateSpatialRadialEmission.c:40,60-69) */
    EfxCurveVector rotationVariation; /* 0x29c x, y random rotation ranges (EfxNode_EvaluateSpatialRadialEmission.c:41,54-57) */
    EfxCurveVector positionRotation; /* 0x2d0 EfxNode_EvaluateSpatialRadialEmission.c:42,48 */
    EfxCurveVector scale;            /* 0x304 EfxNode_EvaluateSpatialRadialEmission.c:46,49 */
} EfxSpatialRadialNodeResource;
SYSTEM_DATA_ASSERT_SIZE(EfxSpatialRadialNodeResource, 0x338); /* EfxNodeResource_RelocateSpatialRadialEmissionTables.c:16 */

/* Kind 4, box: EfxNodeResource_RelocateBoxEmissionTables.c:10-14. */
typedef struct EfxBoxNodeResource {
    EfxNodeResource base;            /* 0x000 */
    EfxCurveVector dimensions;       /* 0x27c EfxNode_EvaluateBoxEmission.c:39,55-117 */
    EfxCurveVector rotation;         /* 0x2b0 EfxNode_EvaluateBoxEmission.c:40,46 */
    EfxCurveVector scale;            /* 0x2e4 EfxNode_EvaluateBoxEmission.c:44,47 */
} EfxBoxNodeResource;
SYSTEM_DATA_ASSERT_SIZE(EfxBoxNodeResource, 0x318); /* EfxNodeResource_RelocateBoxEmissionTables.c:14 */

/* Kind 5, cylindrical: EfxNodeResource_RelocateCylindricalEmissionTables.c:10-17. */
typedef struct EfxCylindricalNodeResource {
    EfxNodeResource base;            /* 0x000 */
    EfxCurve baseRadius;             /* 0x27c chan (EfxNode_EvaluateCylindricalEmission.c:40) */
    EfxCurve radius;                 /* 0x28c chan (EfxNode_EvaluateCylindricalEmission.c:41,64-66) */
    EfxCurve yRotationRange;         /* 0x29c chan (EfxNode_EvaluateCylindricalEmission.c:42,56-61) */
    EfxCurve axialOffset;            /* 0x2ac chan, sampled by verticalSamplingMode (EfxNode_EvaluateCylindricalEmission.c:43,73-83) */
    EfxCurveVector positionRotation; /* 0x2bc EfxNode_EvaluateCylindricalEmission.c:44,50 */
    EfxCurveVector scale;            /* 0x2f0 EfxNode_EvaluateCylindricalEmission.c:48 */
} EfxCylindricalNodeResource;
SYSTEM_DATA_ASSERT_SIZE(EfxCylindricalNodeResource, 0x324); /* EfxNodeResource_RelocateCylindricalEmissionTables.c:17 */

/* Kind 6, random-angle radial: EfxNodeResource_RelocateRandomAngleRadialEmissionTables.c:10-17
 * (the kind 5 layout; 0x29c and 0x2ac are x and z rotation ranges). */
typedef struct EfxRandomAngleRadialNodeResource {
    EfxNodeResource base;            /* 0x000 */
    EfxCurve baseRadius;             /* 0x27c chan (EfxNode_EvaluateRandomAngleRadialEmission.c:45) */
    EfxCurve radius;                 /* 0x28c chan (EfxNode_EvaluateRandomAngleRadialEmission.c:46) */
    EfxCurve xRotationRange;         /* 0x29c chan (EfxNode_EvaluateRandomAngleRadialEmission.c:47) */
    EfxCurve zRotationRange;         /* 0x2ac chan (EfxNode_EvaluateRandomAngleRadialEmission.c:48) */
    EfxCurveVector positionRotation; /* 0x2bc EfxNode_EvaluateRandomAngleRadialEmission.c:49,55 */
    EfxCurveVector scale;            /* 0x2f0 EfxNode_EvaluateRandomAngleRadialEmission.c:53 */
} EfxRandomAngleRadialNodeResource;
SYSTEM_DATA_ASSERT_SIZE(EfxRandomAngleRadialNodeResource, 0x324); /* EfxNodeResource_RelocateRandomAngleRadialEmissionTables.c:17 */

/* Kind 7, discrete radial: EfxNodeResource_RelocateDiscreteRadialEmissionTables.c:11-16. */
typedef struct EfxDiscreteRadialNodeResource {
    EfxNodeResource base;            /* 0x000 */
    EfxCurve radius;                 /* 0x27c chan (EfxNode_EvaluateDiscreteRadialEmission.c:47) */
    EfxCurve stepCount;              /* 0x28c lin: steps around the circle (EfxNode_EvaluateDiscreteRadialEmission.c:48,66-78) */
    EfxCurveVector rotation;         /* 0x29c EfxNode_EvaluateDiscreteRadialEmission.c:49,56 */
    EfxCurveVector scale;            /* 0x2d0 EfxNode_EvaluateDiscreteRadialEmission.c:53,57 */
} EfxDiscreteRadialNodeResource;
SYSTEM_DATA_ASSERT_SIZE(EfxDiscreteRadialNodeResource, 0x304); /* EfxNodeResource_RelocateDiscreteRadialEmissionTables.c:16 */

/* Kind 8, point table: EfxNodeResource_RelocatePointTableEmissionTables.c:14-30. */
#define EFX_NODE_POINT_TABLE_COUNT 0x20 /* EfxNodeResource_RelocatePointTableEmissionTables.c:29 */
typedef struct EfxPointTableNodeResource {
    EfxNodeResource base;            /* 0x000 */
    EfxCurveVector rotation;         /* 0x27c EfxNode_EvaluatePointTableEmission.c:63,69 */
    EfxCurveVector scale;            /* 0x2b0 EfxNode_EvaluatePointTableEmission.c:67 */
    EfxCurve tableSelector;          /* 0x2e4 chan: pointTables index, also read at index + 1 (EfxNode_EvaluatePointTableEmission.c:83-95) */
    u8 pointTableNumbers[EFX_NODE_POINT_TABLE_COUNT]; /* 0x2f4 resource numbers, 0 = none (EfxNodeResource_RelocatePointTableEmissionTables.c:19-25) */
    u8 unk_314[0x10];                /* 0x314 */
    u8 *pointTables[EFX_NODE_POINT_TABLE_COUNT];      /* 0x324 Efx_FindResourceNodeByKeyParts(0, 0x54, number) (EfxNodeResource_RelocatePointTableEmissionTables.c:23-25); +0x14 point count, +0x20 points (EfxNode_EvaluatePointTableEmission.c:4,85-95) */
} EfxPointTableNodeResource;
SYSTEM_DATA_ASSERT_SIZE(EfxPointTableNodeResource, 0x3a4); /* EfxNodeResource_RelocatePointTableEmissionTables.c:30 */

/* ------------------------------------------------------------------------ */
/* Node instance                                                             */
/* ------------------------------------------------------------------------ */

/*
 * Storage: EfxNode_Create allocates 0x13c bytes with
 * Mem_AllocTailByCategory, zeroes them and appends the node to the current
 * node context's list (EfxNode_Create.c:9-18); EfxNode_Release unlinks and
 * frees it with its element pool (EfxNode_Release.c:11-23). The context
 * (gEfxCurrentNodeContext, instance +0x88: EfxInstanceResourceRuntime.c:188)
 * is an EfxNodeContext (below): head and tail (EfxNode_Create.c:14-18,
 * EfxNode_UpdateAll.c:12).
 *
 * compoundKey is the command serial (s16), or'd with the command entry index
 * << 8 when the entry keys by entry (EfxCommand_StartPlayback.c:79-84,
 * EfxCommand_ActivateScheduledNode.c:10-16, EfxCommand_EnsureNodeTransformTree.c:9);
 * a child node takes its emitting node's key (EfxNode_ProcessActivationSlots.c:39).
 * Nodes are found by key, entry id and resource id (EfxNode_Find.c:12) and
 * released by the key's low byte (EfxNode_ReleaseBySerial.c:13).
 */

#define EFX_NODE_SIZE 0x13c /* EfxNode_Create.c:10,12 */

typedef struct EfxNode {
    struct EfxNode *prev;            /* 0x000 EfxNode_Create.c:15; EfxNode_Release.c:11-17 */
    struct EfxNode *next;            /* 0x004 EfxNode_Create.c:14-16; EfxNode_Find.c:11; EfxNode_UpdateAll.c:15; EfxNode_Release.c:13-16 */
    void *owningInstance;            /* 0x008 = gEfxCurrentInstance (EfxNode_Initialize.c:89); no reader found */
    u8 initialized;                  /* 0x00c 1 after EfxNode_Initialize.c:96, 0 on reset (EfxNode_ResetState.c:10); no reader found */
    u8 unk_0d;                       /* 0x00d kept across reset (EfxNode_Initialize.c:88; EfxNode_ResetState.c:11); returned by EfxNode_ActivateFromResources.c:42; no other writer found */
    u8 commandEntryId;               /* 0x00e EfxNode_Initialize.c:91; EfxNode_Find.c:12; EfxNode_ProcessActivationSlots.c:39; EfxElement_InitializeCommonState.c:92 */
    u8 resourceId;                   /* 0x00f low byte of nodeResource->id (EfxNode_Initialize.c:93); EfxNode_Find.c:12; EfxElement_InitializeCommonState.c:91 */
    u32 compoundKey;                 /* 0x010 EfxNode_Initialize.c:90; EfxNode_Find.c:12; EfxNode_Release.c:22; EfxNode_Update.c:55; EfxElement_InitializeCommonState.c:40 */
    u16 elementCapacity;             /* 0x014 = nodeResource->elementCapacity (EfxNode_Initialize.c:92); pool size (EfxNode_Initialize.c:18,36,45) */
    u16 sequentialSampleIndex;       /* 0x016 next step or point when samplingMode is 3 (EfxNode_EvaluateDiscreteRadialEmission.c:74-75; EfxNode_EvaluatePointTableEmission.c:110-112); 0 on reset (EfxNode_ResetState.c:16) */
    s32 emittedElementCount;         /* 0x018 ++ per emission (EfxNode_EmitElement.c:35); emission index (EfxNode_EmitElement.c:67; EfxElement_InitializeSprite.c:92,95) */
    s32 emissionLifetimeTicks;       /* 0x01c 0 = unlimited, else emission stops once the accumulator passes it << 12 (EfxNode_Update.c:38); EfxNode_Initialize.c:99 */
    s32 emissionAccumulatorFx12;     /* 0x020 += increment, reset when bit 31 sets (EfxNode_Update.c:39-42); EfxNode_Initialize.c:98 */
    s32 wholeEmissionAccumulator;    /* 0x024 = accumulator >> 12 (EfxNode_Update.c:44-45); == 0 tests EfxNode_Update.c:68, EfxNode_EmitElement.c:31 */
    s32 emissionCheckAccumulatorFx12; /* 0x028 accumulator at the last emission (EfxNode_Update.c:93-94); 0 on wrap (EfxNode_Update.c:42) */
    EfxElementMatrix emissionMatrix; /* 0x02c emission frame written by every emitter (EfxNode_EvaluateSingleDirectionEmission.c:46; EfxNode_EvaluateBoxEmission.c:139; EfxNode_EvaluatePointTableEmission.c:148); Mtx_SetCurrent EfxNode_EvaluateBoxEmission.c:141, EfxElement_BuildMotionAlignmentMatrixFromPositions.c:24 */
    EfxElementVec4 emissionPosition; /* 0x06c emitted position (EfxNode_EvaluateBoxEmission.c:121-123; EfxNode_EvaluateEmissionState.c:19-21,39-52); attachment offsets (EfxNodeResource_ApplyAttachmentTransform.c:20,37); copied to the element (EfxElement_InitializeCommonState.c:32) */
    EfxElementVec4 positionDelta;    /* 0x07c emission vector (EfxNode_EvaluateSingleDirectionEmission.c:53-60; EfxNode_EvaluateEmissionState.c:22-24; EfxNode_ApplySourceElementState.c:10-12); EfxElement_InitializeCommonState.c:33 */
    EfxElementVec4 positionDeltaStep;       /* 0x08c EfxNode_EmitElement.c:60; EfxNode_ApplySourceElementState.c:13-15; EfxElement_InitializeCommonState.c:111 */
    EfxElementVec4 positionDeltaStepChange; /* 0x09c EfxNode_EmitElement.c:62; EfxNode_ApplySourceElementState.c:16-18; EfxElement_InitializeCommonState.c:112 */
    EfxElementVec4 baseRotation;     /* 0x0ac EfxNode_EmitElement.c:64,68; EfxNode_ApplySourceElementState.c:26-28; EfxElement_InitializeCommonState.c:113 */
    EfxElementVec4 rotationStep;     /* 0x0bc EfxNode_EmitElement.c:69-74; EfxNode_ApplySourceElementState.c:29-31; EfxElement_InitializeCommonState.c:114 */
    EfxElementVec4 baseScale;        /* 0x0cc EfxNode_EmitElement.c:77; EfxNode_ApplySourceElementState.c:34-36; EfxElement_InitializeCommonState.c:115 */
    EfxElementRgba colorModulation;  /* 0x0dc word (EfxNode_EmitElement.c:80; EfxElement_InitializeCommonState.c:116); bytes (EfxNode_ApplySourceElementState.c:38) */
    s32 motionValue0;                /* 0x0e0 EfxNode_EmitElement.c:56; scaled fx12 (EfxNode_ApplySourceElementState.c:21); EfxElement_InitializeCommonState.c:108 */
    s32 motionValue1;                /* 0x0e4 EfxNode_EmitElement.c:57; EfxNode_ApplySourceElementState.c:22; EfxElement_InitializeCommonState.c:109 */
    s32 motionValue2;                /* 0x0e8 EfxNode_EmitElement.c:58; EfxNode_ApplySourceElementState.c:23; EfxElement_InitializeCommonState.c:110 */
    EfxNodeResource *nodeResource;   /* 0x0ec EfxNode_Initialize.c:94; 0 = inert (EfxNode_Update.c:26; EfxNode_EmitElement.c:24; EfxNode_EvaluateEmissionState.c:16); replaced EfxNode_ReplaceResourcePointers.c:14 */
    EfxElementResource *elementResource; /* 0x0f0 EfxNode_Initialize.c:100; element resource +0x44 kind (EfxNode_UpdateFilteredTransformElementsFixedStep.c:23); EfxElement_InitializeCommonState.c:25; EfxNode_EvaluatePointTableEmission.c:82 */
    EfxElement *elementPool;         /* 0x0f4 pool block (EfxNode_Initialize.c:24); freed EfxNode_Release.c:18-20, EfxNode_ResetState.c:9; first slot's kind EfxNode_ReleaseElements.c:9 */
    EfxElement *activeHead;          /* 0x0f8 EfxNode_EmitElement.c:47-52; EfxNode_Update.c:27; EfxNode_DrawElements.c:8; EfxNode_ContainsElement.c:10; EfxElement_Release.c:47 */
    EfxElement *freeHead;            /* 0x0fc EfxNode_Initialize.c:21; EfxNode_EmitElement.c:24,36-40; EfxElement_Release.c:41-42,55-56 */
    EfxElement *activeTail;          /* 0x100 EfxNode_EmitElement.c:43-46,53; EfxNode_DrawElements.c:21; EfxElement_Release.c:52 */
    EfxElement *sourceElement;       /* 0x104 emitting element of a child node (EfxNode_Initialize.c:95; EfxNode_ActivateFromResources.c:32); EfxNode_Update.c:76-80,91; EfxNode_GetSourceTransformId.c:7 */
    u8 alternatingFlipX : 1;         /* 0x108 bit 0: 1 on reset (EfxNode_ResetState.c:27); toggled per sprite (EfxElement_InitializeSprite.c:66-67) */
    u8 alternatingFlipY : 1;         /* 0x108 bit 1: EfxNode_ResetState.c:28; EfxElement_InitializeSprite.c:70-71 */
    u8 sequenceAttachmentPlaybackEnabled : 1; /* 0x108 bit 2: the sequence's flag for nodes without a source element (EfxNode_Initialize.c:105); no reader found */
    u8 unk_108_3 : 5;                /* 0x108 bits 3-7 */
    u8 suppressNewEmission;          /* 0x109 non-zero: update elements only (EfxNode_Update.c:37); 0 on reset (EfxNode_ResetState.c:30) */
    u8 sequenceTag;                  /* 0x10a = command context +0xd (EfxNode_ActivateFromResources.c:33); EfxNode_HasSequenceTag.c:11-13 */
    s8 attachmentIndex;              /* 0x10b command context +0xc attachment index (EfxNode_Initialize.c:104) or the source element's node's (:103); -1 = the first (Efx_GetIndexedAttachmentBattleSlot.c:11,20; BattleEffectActorPaletteRuntime.c:99-110); transform key context (EfxNode_ActivateFromResources.c:30; EfxNode_Release.c:22) */
    EfxElementVec4 previousEmissionPositionSample; /* 0x10c last emissionPosition curve sample (EfxNode_Update.c:70,73,85) */
    EfxElementVec4 emissionDirection; /* 0x11c last movement of the emission position or source element (EfxNode_Update.c:72,80-83; EfxNode_EmitElement.c:28-29); basis direction (EfxNode_EvaluateSingleDirectionEmission.c:37,41-42) */
    EfxElementVec4 basisReference;   /* 0x12c (0, 0x1000, 0) on reset and restart (EfxNode_ResetState.c:32-34; EfxNode_Update.c:86-88); reference axis in/out of Mtx_BuildBasisFrom*Direction (EfxNode_EvaluateSingleDirectionEmission.c:37,42; EfxNode_EvaluateBoxEmission.c:49); w has no access */
} EfxNode;
SYSTEM_DATA_ASSERT_SIZE(EfxNode, EFX_NODE_SIZE);

/* ------------------------------------------------------------------------ */
/* Node context                                                              */
/* ------------------------------------------------------------------------ */

/*
 * Storage: embedded in the effect instance at +0x88. gEfxCurrentNodeContext
 * points at the current instance's context while it updates
 * (EfxInstanceResourceRuntime.c:188), draws (:331), is destroyed (:469) or
 * created (EfxInstanceResourceRuntime.c:594-595), and starts or tests a sequence
 * (EfxHandleSequencePresentationRuntime.c:80,140); the timed events restore
 * it (EfxTimedEvents.c:113,200,224). It holds the instance's node list and
 * the transform keys its nodes reference.
 *
 * Size: EfxNode_InitContext clears 0x20 records of 8 bytes from +0xc
 * (EfxNode_InitContext.c:13-16), so the context reaches 0x10c; the instance
 * block after it starts at instance +0x194 = 0x88 + 0x10c
 * (Efx_CopyInstanceStateToContext.c:34).
 */

#define EFX_NODE_TRANSFORM_KEY_REFERENCE_COUNT 0x20 /* EfxNode_InitContext.c:16; EfxNode_AddTransformKeyReference.c:25; EfxNode_RemoveTransformKeyReference.c:39 */

/*
 * One transform key in use by the context's nodes: a node adds a reference
 * when it activates (EfxNode_ActivateFromResources.c:30) and removes it on
 * release, which releases the transform when it returns 0
 * (EfxNode_Release.c:22); a finished command requests the release of its
 * serial's keys (EfxSequence_Update.c:52). The records stay packed: a free
 * record (compoundKey -1) ends the search, and freeing one moves the later
 * records down (EfxNode_RemoveTransformKeyReference.c:17-30;
 * EfxNode_RequestTransformKeyRelease.c:15-28).
 */
typedef struct EfxTransformKeyReference {
    s32 compoundKey;                 /* 0x0 EfxNode.compoundKey; -1 = free (EfxNode_InitContext.c:13; EfxNode_AddTransformKeyReference.c:11,15-16); low byte is the serial (EfxNode_RequestTransformKeyRelease.c:13) */
    s8 attachmentIndex;              /* 0x4 EfxNode.attachmentIndex (EfxNode_AddTransformKeyReference.c:11,17; EfxNode_Release.c:22) or command context +0xc, the node's source (efx_sequence_state.h:12; EfxSequence_Update.c:50-52; EfxNode_Initialize.c:104) */
    u8 releasePending : 1;           /* 0x5 bit 0: release requested while referenced (EfxNode_RequestTransformKeyRelease.c:31); 0 on add (EfxNode_AddTransformKeyReference.c:19); the last removal then frees the record (EfxNode_RemoveTransformKeyReference.c:16) */
    u8 unk_5_1 : 7;                  /* 0x5 bits 1-7 */
    s16 referenceCount;              /* 0x6 EfxNode_AddTransformKeyReference.c:12,18; EfxNode_RemoveTransformKeyReference.c:14-15; 0 = release now (EfxNode_RequestTransformKeyRelease.c:14) */
} EfxTransformKeyReference;
SYSTEM_DATA_ASSERT_SIZE(EfxTransformKeyReference, 8); /* stride: EfxNode_AddTransformKeyReference.c:23 */

typedef struct EfxNodeContext {
    s32 elapsedTicks;                /* 0x000 += whole ticks per update (EfxNode_UpdateAll.c:11); 0 on init and release (EfxNode_InitContext.c:10; EfxNode_ReleaseAll.c:19); stamped into EfxElement.creationContextStamp (EfxElement_InitializeCommonState.c:139; EfxElement_UpdateCommonState.c:22) */
    EfxNode *head;                   /* 0x004 EfxNode_Create.c:18; EfxNode_Release.c:14; EfxNode_UpdateAll.c:12; EfxNode_Find.c:7; != 0 counts as pending work (Efx_UpdateSequenceContexts.c:91) and holds back the completion command (EfxSequence_Update.c:140-147) */
    EfxNode *tail;                   /* 0x008 EfxNode_Create.c:14-17; EfxNode_Release.c:17; EfxNode_InitContext.c:9; EfxNode_ReleaseAll.c:18 */
    EfxTransformKeyReference transformKeyReferences[EFX_NODE_TRANSFORM_KEY_REFERENCE_COUNT]; /* 0x00c EfxNode_InitContext.c:13; EfxNode_AddTransformKeyReference.c:7 */
} EfxNodeContext;
SYSTEM_DATA_ASSERT_SIZE(EfxNodeContext, 0x10c); /* EfxNode_InitContext.c:13-16; Efx_CopyInstanceStateToContext.c:34 */

extern EfxNode *gEfxCurrentNode;
extern EfxNodeContext *gEfxCurrentNodeContext;
typedef struct {
    EfxNodeResource **resources;
} EfxNodeResourceTableView;
SYSTEM_DATA_ASSERT_SIZE(EfxNodeResourceTableView, 4);
extern EfxNodeResourceTableView *gEfxCurrentNodeResourceTableSlot;

EfxNodeResource *EfxNodeResource_Allocate(u32 resourceId, u8 kindSelector, s32 payloadBytes);
void EfxNodeResource_RelocateByKind(EfxNodeResource *resource, s32 relocationDelta);

void EfxNode_ReleaseAll(void);
u32 EfxNode_ActivateFromResources(s32 nodeResourceId, s32 elementResourceId, s32 emissionLifetimeTicks,
    s32 activationInputFx12, s32 compoundKey, s32 commandEntryId, EfxElement *sourceElement);

#endif
