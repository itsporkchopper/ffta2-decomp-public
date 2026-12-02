#ifndef FFTA2_EFX_ELEMENT_H
#define FFTA2_EFX_ELEMENT_H

#include "types.h"
#include "assert_size.h"
#include "efx_element_resource.h"

/*
 * The effect element instance: one particle-like object emitted by an effect
 * node. File references are src/main/ files.
 *
 * Storage: each node owns a heap pool of node resource +0x252 elements
 * (EfxNode_Initialize.c:92), allocated with Mem_AllocTailByCategory and
 * zeroed (EfxNode_Initialize.c:18-20), stored at node +0xf4 with the free
 * list at node +0xfc and the active list at node +0xf8 / +0x100
 * (EfxNode_Initialize.c:21-24), and freed as one block with the node
 * (EfxNode_ResetState.c:9, EfxNode_Release.c:18-20). The pool stride depends on the element kind
 * (element resource +0x44): EfxNode_Initialize.c:108-119. Byte 0 of every
 * slot is set to that kind (EfxNode_Initialize.c:41) and the slots are
 * chained through prev (+0x14) and next (+0x18) (EfxNode_Initialize.c:31-39).
 * The pool is not part of EfxPoolSharedState (efx_pool_shared_state.h).
 *
 * EfxElement is the 0x1f8-byte part every kind shares: kind 0 elements are
 * exactly that size (EfxNode_Initialize.c:108), and every kind initialiser
 * and update runs EfxElement_InitializeCommonState /
 * EfxElement_UpdateCommonState on it first (EfxElement_InitializeByKind.c:12,
 * EfxElement_InitializeSprite.c, EfxElement_UpdateSprite.c and the others).
 * Each pooled kind has its own record below: EfxElement, then the kind's tail
 * from 0x1f8, sized by its pool stride. The same tail offset means different
 * things in different kinds.
 *
 * A field is named only where a cited line shows what the code does with it;
 * the others are unk_XX. The node (+0x4) is an EfxNode (efx_node.h), declared
 * here only as struct EfxNode because efx_node.h includes this header. The
 * element resource (+0x10) is an EfxElementResource (efx_element_resource.h,
 * included here for it); a kind's record (EfxSpriteElementResource and the
 * others there) extends it. The node resource (+0xc, EfxNodeResource in
 * efx_node.h) stays an untyped pointer until its readers move to that type.
 */

struct EfxNode;

#define EFX_ELEMENT_SIZE 0x1f8 /* kind 0 pool stride (EfxNode_Initialize.c:108) */
#define EFX_ELEMENT_ACTIVATION_SLOT_COUNT 8 /* EfxElement_InitializeCommonState.c:127-132; EfxNode_ProcessActivationSlots.c:43 */
#define EFX_ELEMENT_IDENTITY_COLOR_MODULATION 0x10101010 /* EfxElement_InitializeCommonState.c:116-117; tested EfxElement_UpdateOamSpriteCurves.c:68 */

/* flags (0x01) bits */
#define EFX_ELEMENT_FLAG_DRAW_SKIP_PHASE 0x1           /* toggled each draw-skip period, draw skipped when it turns on (EfxElement_DrawByKind.c:9-10); cleared EfxElement_InitializeCommonState.c:135 */
#define EFX_ELEMENT_FLAG_REFRESH_TRANSFORM_SNAPSHOT 0x2 /* set EfxElement_InitializeCommonState.c:68,80; UpdateCommonState recopies the transform into transformMatrices (EfxElement_UpdateCommonState.c:75-80) */
#define EFX_ELEMENT_FLAG_TRACK_SOURCE_ELEMENT 0x4       /* set EfxElement_InitializeCommonState.c:98; UpdateCommonState follows the source element's position (EfxElement_UpdateCommonState.c:82-89) */

/* A position, delta, angle or scale vector: x, y, z fx32 and an unused
 * fourth word. Copied and passed as 16 bytes (EfxElement_InitializeCommonState.c:32-33,
 * Vec3_AddTo in EfxElement_UpdateCommonState.c:59-68). w is written alone only
 * as the last word of a matrix row (EfxElement_UpdateSpriteCurvesAndTransform.c:66,
 * EfxElement_UpdateMeshCurvesAndTransform.c:63). Components are read signed:
 * positionDelta.y / .z are sign-extended to s64 (EfxElement_DrawSpriteResource.c:48-49),
 * drawPosition.x / .y divided signed (EfxElementOamSprites.c:57-58). */
typedef struct EfxElementVec4 {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} EfxElementVec4;
SYSTEM_DATA_ASSERT_SIZE(EfxElementVec4, 0x10);

EfxElementVec4 Curve_EvaluateVector(EfxCurveVector *vectorCurveGroup, s32 evaluationIndex);

/* A 4x4 fx32 matrix as four rows; row 3 is the translation. Built and used
 * whole by MTX_Identity44_ (EfxElement_InitializeCommonState.c:94,96),
 * Mtx_BuildFromRotation / MTX_Concat44 / MTX_ScaleApply44
 * (EfxElement_UpdateSpriteCurvesAndTransform.c:58,62,64;
 * EfxElement_UpdateMeshCurvesAndTransform.c:40,47,61). */
typedef struct EfxElementMatrix {
    EfxElementVec4 rows[4];
} EfxElementMatrix;
SYSTEM_DATA_ASSERT_SIZE(EfxElementMatrix, 0x40);

/* A packed colour: red, green, blue, alpha bytes (0-0x1f each). Written as a
 * word from Curve_EvaluateColorChannels and read per channel (unsigned bytes). */
typedef union EfxElementRgba {
    u32 rgba;         /* whole word: EfxElement_UpdateOamSpriteCurves.c:67, EfxElement_UpdateSpriteCurvesAndTransform.c:31 */
    u8 channels[4];   /* r, g, b, a: EfxElement_DrawTransformed3DQuad.c:26-29, EfxElement_UpdateDualScreen3DState.c:58 */
} EfxElementRgba;
SYSTEM_DATA_ASSERT_SIZE(EfxElementRgba, 4);

/* A random texture U/V offset per component, drawn at initialisation from the
 * component block's bounds (resource stride 0xd8) and added to the evaluated
 * texture parameters at draw time. */
typedef struct EfxElementTextureOffset {
    s32 u; /* EfxElement_InitializeMesh.c:30-31, EfxElement_InitializeRandomizedState.c:27-28, EfxElement_InitializeRibbonSegments.c:30-31 */
    s32 v; /* EfxElement_InitializeMesh.c:32-33, EfxElement_InitializeRandomizedState.c:29-30, EfxElement_InitializeRibbonSegments.c:32-33 */
} EfxElementTextureOffset;
SYSTEM_DATA_ASSERT_SIZE(EfxElementTextureOffset, 8);

typedef struct EfxElement {
    u8 kind;                         /* 0x000 element kind, = element resource +0x44 (EfxElement_InitializeCommonState.c:125; pool init EfxNode_Initialize.c:41); dispatched by EfxElement_InitializeByKind.c:11, EfxElement_UpdateByKind.c:6, EfxElement_DrawByKind.c:13, EfxElement_Release.c:18; pool kind read EfxNode_ReleaseElements.c:9 */
    union {
        u8 flags;                    /* 0x001 whole byte with the EFX_ELEMENT_FLAG_* masks (EfxElement_InitializeCommonState.c:30-31,68,80,98,135) */
        struct {
            u8 drawSkipPhase : 1;            /* bit 0 EfxElement_DrawByKind.c:9-10 */
            u8 refreshTransformSnapshot : 1; /* bit 1 EfxElement_UpdateCommonState.c:75 */
            u8 trackSourceElement : 1;       /* bit 2 EfxElement_UpdateCommonState.c:82 */
        };
    };
    u16 drawSkipCounter;             /* 0x002 counts draws up to element resource +0x4d (EfxElement_DrawByKind.c:6-8); 0 at init (EfxElement_InitializeCommonState.c:134) */
    struct EfxNode *node;            /* 0x004 emitting node (EfxElement_InitializeCommonState.c:27); its compoundKey and commandEntryId (EfxNode_ProcessActivationSlots.c:39), attachmentIndex (EfxNode_Initialize.c:102; BattleEffectActorPaletteRuntime.c:99-110), emissionMatrix (EfxElement_BuildMotionAlignmentMatrixFromPositions.c:24) */
    u8 *transformMatrix;             /* 0x008 bound transform matrix pair or transformMatrices (EfxElement_InitializeCommonState.c:29-102); != 0: Mtx_SetCurrent and transform the position (EfxElement_UpdateSpriteCurvesAndTransform.c:59-62, EfxElement_UpdateOamSpriteCurves.c:30-31); +0x40 is the MTX_Concat44 right operand (EfxElement_UpdateSpriteCurvesAndTransform.c:62) */
    u8 *nodeResource;                /* 0x00c node resource record (EfxElement_InitializeCommonState.c:23); EfxNode_ProcessActivationSlots.c:11, EfxNode_GetSourceTransformId.c:10, EfxNode_ReplaceResourcePointers.c:19-20, EfxNode_EvaluateEmissionState.c:44 */
    EfxElementResource *elementResource; /* 0x010 element resource record (EfxElement_InitializeCommonState.c:25); EfxElement_UpdateCommonState.c:37, EfxNode_ReplaceResourcePointers.c:21-22, EfxElement_DrawByKind.c:5, EfxElement_Release.c:15 */
    struct EfxElement *prev;         /* 0x014 pool list link: EfxNode_Initialize.c:31-34, EfxNode_EmitElement.c:39-50, EfxNode_DrawElements.c:24, EfxElement_Release.c:42-54 */
    struct EfxElement *next;         /* 0x018 pool list link: EfxNode_Initialize.c:36-39, EfxNode_EmitElement.c:38-51, EfxNode_DrawElements.c:14, EfxNode_ContainsElement.c:14, EfxNode_UpdateElementsFixedStep.c:14, EfxNode_ReplaceResourcePointers.c:24, EfxElement_Release.c:45-55 */
    u32 creationContextStamp;        /* 0x01c = gEfxCurrentNodeContext->elapsedTicks at creation (EfxElement_InitializeCommonState.c:139); the update returns while it still matches (EfxElement_UpdateCommonState.c:22) */
    s32 evaluationAccumulatorFx12;   /* 0x020 ticks in fx12: += increment, reset when bit 31 sets (EfxElement_UpdateCommonState.c:23-26); >> 12 (asr) EfxNode_ProcessActivationSlots.c:9-10 */
    s32 wholeEvaluationAccumulator;  /* 0x024 = accumulator >> 12 (EfxElement_UpdateCommonState.c:36); == 0 tests EfxNode_EmitElement.c:27, EfxElement_BuildMotionAlignmentMatrixFromPositions.c:12, EfxElement_DrawMeshComponents.c:63 */
    s32 evaluationIndex;             /* 0x028 curve x: whole accumulator, mod the resource +0x40 modulus when +0x47 is set (EfxElement_UpdateCommonState.c:38-42); signed compare EfxElement_UpdateSpriteCurvesAndTransform.c:28-29, read (u32) EfxElement_DrawSpriteResource.c:81 */
    u32 evaluationUpdateCount;       /* 0x02c ++ per update that advances (EfxElement_UpdateCommonState.c:35); 0 at init (EfxElement_InitializeCommonState.c:133) */
    s32 lifetimeTicks;               /* 0x030 node resource +0x20 curve at emission (EfxElement_InitializeCommonState.c:107); non-zero: released once the accumulator passes it << 12 (EfxElement_UpdateCommonState.c:28-31) */
    s32 motionValue0;                /* 0x034 node value 0 (EfxElement_InitializeCommonState.c:108); multiplies resource channel 0 (EfxElement_UpdateCommonState.c:44) */
    s32 motionValue1;                /* 0x038 node value 1 (EfxElement_InitializeCommonState.c:109); plus resource channel 1 (EfxElement_UpdateCommonState.c:47) */
    s32 motionValue2;                /* 0x03c node value 2 (EfxElement_InitializeCommonState.c:110); plus resource channel 2 (EfxElement_UpdateCommonState.c:46) */
    EfxElementVec4 localPosition;    /* 0x040 node emission position (EfxElement_InitializeCommonState.c:32); += positionDelta (EfxElement_UpdateCommonState.c:66); emission origin for child nodes (EfxNode_EvaluateEmissionState.c:45-52) */
    EfxElementVec4 currentPosition;  /* 0x050 transformed position (EfxElement_InitializeCommonState.c:44,103; EfxElement_RefreshTransformedPosition.c:14); read by child emitters (EfxNode_EmitElement.c:28, EfxNode_EvaluateEmissionState.c:39-41, EfxNode_Update.c:78, EfxElement_UpdateCommonState.c:86-87) */
    EfxElementVec4 previousPosition; /* 0x060 last currentPosition (EfxElement_InitializeCommonState.c:106, EfxElement_UpdateSpriteCurvesAndTransform.c:67); subtrahend EfxNode_EmitElement.c:29, EfxNode_Update.c:79, EfxElement_BuildMotionAlignmentMatrix.c:6 */
    EfxElementVec4 untransformedPosition;         /* 0x070 mesh: last position before the transform (EfxElement_UpdateMeshCurvesAndTransform.c:42-43); current position for the motion basis (:58) */
    EfxElementVec4 previousUntransformedPosition; /* 0x080 mesh: previous untransformedPosition (EfxElement_UpdateMeshCurvesAndTransform.c:42, :57) */
    EfxElementVec4 positionDelta;    /* 0x090 per-tick motion (EfxElement_InitializeCommonState.c:33; EfxElement_UpdateCommonState.c:59-66); added to a child node (EfxNode_ApplySourceElementState.c:10-12) */
    EfxElementVec4 positionDeltaStep;       /* 0x0a0 EfxElement_InitializeCommonState.c:111; EfxElement_UpdateCommonState.c:59,62,67; EfxNode_ApplySourceElementState.c:13-15 */
    EfxElementVec4 positionDeltaStepChange; /* 0x0b0 EfxElement_InitializeCommonState.c:112; EfxElement_UpdateCommonState.c:67; EfxNode_ApplySourceElementState.c:16-18 */
    EfxElementVec4 baseRotation;     /* 0x0c0 EfxElement_InitializeCommonState.c:113; += rotationStep and masked to 16 bits (EfxElement_UpdateCommonState.c:68-72); added to rotation (EfxElement_UpdateSpriteCurvesAndTransform.c:47) */
    EfxElementVec4 rotationStep;     /* 0x0d0 EfxElement_InitializeCommonState.c:114; EfxElement_UpdateCommonState.c:68; EfxNode_ApplySourceElementState.c:29-31 */
    EfxElementVec4 baseScale;        /* 0x0e0 EfxElement_InitializeCommonState.c:115; factors of Vec3_MultiplyComponentsFx32InPlace (EfxElement_UpdateSpriteCurvesAndTransform.c:56) */
    EfxElementVec4 rotation;         /* 0x0f0 angles, low 16 bits used (EfxElement_DrawTransformed3DQuad.c:65-68); = baseRotation at init (EfxElement_InitializeCommonState.c:120), curve sample (EfxElement_UpdateSpriteCurvesAndTransform.c:45); EfxNode_ApplySourceElementState.c:26-28 */
    EfxElementVec4 scale;            /* 0x100 fx12 (EfxElement_InitializeCommonState.c:121; MTX_ScaleApply44 EfxElement_UpdateSpriteCurvesAndTransform.c:64); EfxNode_ApplySourceElementState.c:34-36 */
    EfxElementVec4 motionDirection;  /* 0x110 mesh: last non-zero position difference (EfxElement_BuildMotionAlignmentMatrixFromPositions.c:15-16), x and y zeroed on the first update (:19-20); Mtx_BuildBasisFromYDirection direction (:27) */
    EfxElementVec4 basisReference;   /* 0x120 (0, 0x1000, 0) at init (EfxElement_InitializeCommonState.c:136-138) and on the first update (EfxElement_BuildMotionAlignmentMatrixFromPositions.c:21-23); transformed and passed to Mtx_BuildBasisFromYDirection (:25,27) */
    EfxElementMatrix transformMatrices[2]; /* 0x130 copy of a transform's matrix pair. Copies 0x80 bytes (EfxElement_InitializeCommonState.c:51,66,78) or 0x30 plus 0x40 (EfxElement_UpdateCommonState.c:78-79).
                                             Identity at initialization (EfxElement_InitializeCommonState.c:94,96).
                                             Row 3 takes the source element position (EfxElement_InitializeCommonState.c:95,97; EfxElement_UpdateCommonState.c:86-87). */
    s32 activationMarks[EFX_ELEMENT_ACTIVATION_SLOT_COUNT]; /* 0x1b0 -1 at init (EfxElement_InitializeCommonState.c:129); whole tick of the last activation per node slot (EfxNode_ProcessActivationSlots.c:19-32) */
    EfxElementRgba colorModulation;  /* 0x1d0 node colour or identity (EfxElement_InitializeCommonState.c:116-118); right operand of Color_MultiplyRgbaBytes (EfxElement_UpdateSpriteCurvesAndTransform.c:33-34); EfxNode_ApplySourceElementState.c:38 */
    EfxElementRgba drawColor;        /* 0x1d4 evaluated colour times colorModulation (EfxElement_UpdateSpriteCurvesAndTransform.c:42, EfxElement_UpdateOamSpriteCurves.c:67-71); bytes read EfxElement_ModulateAndQueueBgPalette.c:23-25, EfxElement_DrawTransformed3DQuad.c:26-29 */
    s32 motionChannel0;              /* 0x1d8 motionValue0 * channel >> 12 (EfxElement_UpdateCommonState.c:48); EfxNode_ApplySourceElementState.c:21 */
    s32 motionChannel1;              /* 0x1dc EfxElement_UpdateCommonState.c:50; EfxNode_ApplySourceElementState.c:22 */
    s32 motionChannel2;              /* 0x1e0 EfxElement_UpdateCommonState.c:49; EfxNode_ApplySourceElementState.c:23 */
    u16 transformResourceId;         /* 0x1e4 binding 7 and 9 (EfxElement_InitializeCommonState.c:58-60,74-75); EfxElement_UpdateCommonState.c:76; EfxNode_GetSourceTransformId.c:17 */
    u8 unk_1e6[2];                   /* 0x1e6 */
    u32 creationNodeKey;             /* 0x1e8 = gEfxCurrentNode->compoundKey (EfxElement_InitializeCommonState.c:144); compared with the instance release serial (EfxElement_InitColorModulation.c:10,16) */
    struct EfxElement *sourceElement; /* 0x1ec binding 10 (EfxElement_InitializeCommonState.c:89); EfxNode_ContainsElement target and +0x50 source (EfxElement_UpdateCommonState.c:85-87) */
    u32 sourceNodeKey;               /* 0x1f0 source element's node compoundKey (EfxElement_InitializeCommonState.c:90); EfxNode_Find key (EfxElement_UpdateCommonState.c:83) */
    u16 sourceNodeResourceId;        /* 0x1f4 source element's node resourceId (EfxElement_InitializeCommonState.c:91); EfxNode_Find resource id (EfxElement_UpdateCommonState.c:83) */
    u16 sourceNodeCommandEntryId;    /* 0x1f6 source element's node commandEntryId (EfxElement_InitializeCommonState.c:92); EfxNode_Find entry id (EfxElement_UpdateCommonState.c:83) */
} EfxElement;
SYSTEM_DATA_ASSERT_SIZE(EfxElement, EFX_ELEMENT_SIZE);

/* Kind 2 sprite sequence playback state (4 bytes at sprite element +0x259). */
typedef struct EfxSpritePlaybackState {
    u8 entryIndex;                   /* +0 (0x259) EfxElement_InitializeSprite.c:119; Efx_GetSpriteSequenceEntryForPlaybackState.c:16-18 */
    u8 entryProgress;                /* +1 (0x25a) EfxElement_InitializeSprite.c:88; += whole increment (EfxElement_UpdateSprite.c:8) */
    u8 lastFrameEntryIndex;          /* +2 (0x25b) EfxElement_InitializeSprite.c:120; Efx_GetSpriteSequenceEntryForPlaybackState.c:18 */
    u8 endMode;                      /* +3 (0x25c) EfxElement_InitializeSprite.c:122,124; switch Efx_GetSpriteSequenceEntryForPlaybackState.c:47 */
} EfxSpritePlaybackState;
SYSTEM_DATA_ASSERT_SIZE(EfxSpritePlaybackState, 4);

/* Kind 2, sprite: stride 0x260 (EfxNode_Initialize.c:109). */
typedef struct EfxSpriteElement {
    EfxElement base;                 /* 0x000 */
    EfxElementMatrix drawMatrix;     /* 0x1f8 Mtx_BuildFromRotation / MTX_Concat44 / MTX_ScaleApply44 (EfxElement_UpdateSpriteCurvesAndTransform.c:58,62,64); row 3 = drawPosition, w = 0x1000 (:66-67); drawParameters.transformMatrix (EfxElement_DrawSpriteResource.c:66; rows 0-3 read Efx_DrawSpriteResourceFrame.c:258-272, row 3 :181-183) */
    EfxElementVec4 drawPosition;     /* 0x238 localPosition or the position curve (EfxElement_UpdateSpriteCurvesAndTransform.c:21-25), transformed (:62); copied to currentPosition (:69) */
    EfxElementRgba color;            /* 0x248 colour curve (EfxElement_UpdateSpriteCurvesAndTransform.c:31); alpha byte scaled (:37-40); times colorModulation (:35) */
    s32 drawSortDepthBias;           /* 0x24c depth bias curve (EfxElement_UpdateSpriteCurvesAndTransform.c:27); EfxElement_DrawSpriteResource.c:90,110 */
    s32 cachedRotationZ;             /* 0x250 0 at init (EfxElement_InitializeSprite.c:54); last motion-aligned rotation.z, reused when the projected delta is short (EfxElement_DrawSpriteResource.c:55,60) */
    u16 colorCurveIndexOffset;       /* 0x254 random (EfxElement_InitializeSprite.c:115,117); subtracted from evaluationIndex for the colour curve (EfxElement_UpdateSpriteCurvesAndTransform.c:28) */
    u8 flipX;                        /* 0x256 EfxElement_InitializeSprite.c:56,60,67; EfxElement_DrawSpriteResource.c:71 */
    u8 flipY;                        /* 0x257 EfxElement_InitializeSprite.c:57,63,71; EfxElement_DrawSpriteResource.c:72 */
    u8 frameIndexOffset;             /* 0x258 EfxElement_InitializeSprite.c:75,92,111; 0xff = none, else added to the frame index (EfxElement_DrawSpriteResource.c:85-86) */
    EfxSpritePlaybackState playback; /* 0x259 passed by address to Efx_GetSpriteSequenceEntryForPlaybackState (EfxElement_DrawSpriteResource.c:102) */
    u8 textureXFlipEnabled;          /* 0x25d Efx_GetNewSpriteTextureXFlipEnabled result (EfxElement_InitializeSprite.c:126); == 1 mirrors rotation.z (EfxElement_UpdateSpriteCurvesAndTransform.c:50-51); draw reverseTextureU bit (EfxElement_DrawSpriteResource.c:92,112) */
    u8 unk_25e[2];                   /* 0x25e */
} EfxSpriteElement;
SYSTEM_DATA_ASSERT_SIZE(EfxSpriteElement, 0x260);

/* Kind 5, mesh: stride 0x274 (EfxNode_Initialize.c:110). */
typedef struct EfxMeshElement {
    EfxElement base;                 /* 0x000 */
    EfxElementVec4 drawPosition;     /* 0x1f8 position curve (EfxElement_UpdateMeshCurvesAndTransform.c:30) plus localPosition, transformed (:42,47); InitColorModulation 2nd argument (EfxElement_DrawMeshComponents.c:65) */
    EfxElementRgba color;            /* 0x208 colour curve (EfxElement_UpdateMeshCurvesAndTransform.c:33); alpha byte scaled (:38-39); copied to drawColor (:40) */
    EfxElementMatrix drawMatrix;     /* 0x20c EfxElement_UpdateMeshCurvesAndTransform.c:40,47,54,58,61; row 3 = drawPosition, w = 0x1000 (:63-64); copied whole to the draw parameters (EfxElement_DrawMeshComponents.c:67) */
    s32 drawSortDepthBias;           /* 0x24c depth bias curve (EfxElement_UpdateMeshCurvesAndTransform.c:31); EfxElement_DrawMeshComponents.c:78 */
    s32 meshResourceIndex;           /* 0x250 random below resource +0x4d1 (EfxElement_InitializeMesh.c:43-57); mesh pointer table index */
    EfxElementTextureOffset componentTextureOffsets[4]; /* 0x254 written for 2 components (EfxElement_InitializeMesh.c:24-40), read for 4 (EfxElement_DrawMeshComponents.c:137-138,146) */
} EfxMeshElement;
SYSTEM_DATA_ASSERT_SIZE(EfxMeshElement, 0x274);

/* Kind 0xa2, orthographic components: stride 0x270 (EfxNode_Initialize.c:111). */
typedef struct EfxOrthographicElement {
    EfxElement base;                 /* 0x000 */
    u8 unk_1f8[0x24c - 0x1f8];       /* 0x1f8 */
    EfxElementTextureOffset componentTextureOffsets[2]; /* 0x24c EfxElement_InitializeRandomizedState.c:27-34; EfxElement_DrawOrthographicComponents.c:412-413,431 */
    u8 unk_25c[0x26c - 0x25c];       /* 0x25c */
    s32 unk_26c;                     /* 0x26c = 0x1000 (EfxElement_RefreshTransformedPosition.c:15); no reader found */
} EfxOrthographicElement;
SYSTEM_DATA_ASSERT_SIZE(EfxOrthographicElement, 0x270);

/* Kind 0xd, OAM sprites: stride 0x218 (EfxNode_Initialize.c:112). */
typedef struct EfxOamSpriteElement {
    EfxElement base;                 /* 0x000 */
    EfxElementVec4 drawPosition;     /* 0x1f8 position curve (EfxElement_UpdateOamSpriteCurves.c:28) plus localPosition, transformed (:34,37); copied to currentPosition (:40); x, y signed to pixels (EfxElementOamSprites.c:57-58) */
    u8 *spriteFrame;                 /* 0x208 frame record (EfxElement_InitializeOamSprites.c:24, EfxElement_UpdateOamSpriteCurves.c:75-76); EfxElementOamSprites.c:77-79 */
    u8 unk_20c[4];                   /* 0x20c */
    s32 blendCoefficientA;           /* 0x210 curve clamped 0-0x10 (EfxElement_UpdateOamSpriteCurves.c:48-53); G2x_SetBlendAlpha_ (EfxElementOamSprites.c:76) */
    s32 blendCoefficientB;           /* 0x214 EfxElement_UpdateOamSpriteCurves.c:57-62; EfxElementOamSprites.c:76 */
} EfxOamSpriteElement;
SYSTEM_DATA_ASSERT_SIZE(EfxOamSpriteElement, 0x218);

/* Kind 0xe, BG3: stride 0x214 (EfxNode_Initialize.c:113). */
typedef struct EfxBg3Element {
    EfxElement base;                 /* 0x000 */
    EfxElementVec4 drawPosition;     /* 0x1f8 EfxElement_EvaluateBg3Curves.c:23-30; x, y signed to the affine origin (EfxElement_ApplyBg3BlendAndQueueAffine.c:39-42) */
    u8 unk_208[4];                   /* 0x208 */
    s32 blendCoefficientA;           /* 0x20c EfxElement_InitializeBg3.c:15; EfxElement_EvaluateBg3Curves.c:37-43; EfxElement_ApplyBg3BlendAndQueueAffine.c:38 */
    s32 blendCoefficientB;           /* 0x210 EfxElement_InitializeBg3.c:16; EfxElement_EvaluateBg3Curves.c:44-50; EfxElement_ApplyBg3BlendAndQueueAffine.c:38 */
} EfxBg3Element;
SYSTEM_DATA_ASSERT_SIZE(EfxBg3Element, 0x214);

/* Kind 0xd2, HBlank wave: stride 0x204 (EfxNode_Initialize.c:114). */
typedef struct EfxHBlankElement {
    EfxElement base;                 /* 0x000 */
    s32 waveAmplitude;               /* 0x1f8 resource +0x50 curve (GraphicsHBlankEffects.c:113); copied out (:116) */
    s32 scanlineFrequency;           /* 0x1fc resource +0x60 curve (GraphicsHBlankEffects.c:114, :117) */
    s32 phaseStep;                   /* 0x200 resource +0x70 curve (GraphicsHBlankEffects.c:115, :118) */
} EfxHBlankElement;
SYSTEM_DATA_ASSERT_SIZE(EfxHBlankElement, 0x204);

/* One actor touched by a kind 0xd4 element (BattleEffectActorPaletteRuntime.c:50-64). */
typedef struct EfxActorPaletteRecord {
    void *actor;                     /* 0x00 UnitActor; BattleEffectActorPaletteRuntime.c:53; 0 ends the list (:467); key of BattleEffect_FindActorPaletteRecord.c:9 */
    u16 *sourcePalette;              /* 0x04 BattleEffectActorPaletteRuntime.c:61-62, :238; freed :861-863 */
    u16 *outputPalette;              /* 0x08 BattleEffectActorPaletteRuntime.c:57-58, :248; freed :865-867 */
    u32 paletteByteCount;            /* 0x0c BattleEffectActorPaletteRuntime.c:56; halved unsigned (:253) */
    u32 paletteDestinationAddress;   /* 0x10 UnitActor_GetPaletteAddress (BattleEffectActorPaletteRuntime.c:59, :253) */
} EfxActorPaletteRecord;
SYSTEM_DATA_ASSERT_SIZE(EfxActorPaletteRecord, 0x14);

/* Kind 0xd4, battle actor palette: stride 0x384 (EfxNode_Initialize.c:115). */
typedef struct EfxActorPaletteElement {
    EfxElement base;                 /* 0x000 */
    EfxElementVec4 actorRotation;    /* 0x1f8 resource +0x50 curve (BattleEffectActorPaletteRuntime.c:334-336); z masked to 16 bits (:338), UnitActor_SetRotation (:229, :255) */
    EfxElementVec4 actorScale;       /* 0x208 resource +0x84 curve (BattleEffectActorPaletteRuntime.c:338-340); x, y to UnitActor_SetScale (:230, :256) */
    EfxElementRgba color;            /* 0x218 resource +0xb8 colour curve (BattleEffectActorPaletteRuntime.c:317-318); channels doubled and clamped (:321-333); alpha to the actor (:228, :254) */
    EfxActorPaletteRecord actorPalettes[0x12]; /* 0x21c zeroed (BattleEffectActorPaletteRuntime.c:84); loops < 0x12 (:471, :871; BattleEffect_FindActorPaletteRecord.c:12) */
} EfxActorPaletteElement;
SYSTEM_DATA_ASSERT_SIZE(EfxActorPaletteElement, 0x384);

/* Kind 0xd5, scene colour: stride 0x228 (EfxNode_Initialize.c:116). */
typedef struct EfxSceneColorElement {
    EfxElement base;                 /* 0x000 */
    EfxElementRgba color;            /* 0x1f8 resource +0x50 colour curve (EfxElementSceneColor.c:182-183); channels doubled and clamped (:209-227); alpha to layer 1 (:238) */
    EfxElementVec4 sceneOffset;      /* 0x1fc resource +0x94 curve (EfxElementSceneColor.c:234-235); x, y negated by instance flags (:263-268), signed scaled offsets (:275-297) */
    EfxElementVec4 sceneRoll;        /* 0x20c resource +0xc8 curve (EfxElementSceneColor.c:248-249); z as a 16-bit angle (:279-300) */
    u16 savedLayer0Color;            /* 0x21c the 12 bytes from here zeroed (EfxElementSceneColor.c:62); Map_GetLayerColor(0) (:78) */
    u8 unk_21e;                      /* 0x21e */
    u8 savedLayer0Intensity;         /* 0x21f EfxElementSceneColor.c:65 */
    u16 savedLayer2Color;            /* 0x220 EfxElementSceneColor.c:66 */
    u8 unk_222;                      /* 0x222 */
    u8 savedLayer2Intensity;         /* 0x223 EfxElementSceneColor.c:67 */
    u16 savedLayer1Color;            /* 0x224 EfxElementSceneColor.c:68; restored (:331) */
    u8 savedLayer1Alpha;             /* 0x226 EfxElementSceneColor.c:69; restored (:333) */
    u8 savedLayer1Intensity;         /* 0x227 EfxElementSceneColor.c:70; restored (:335) */
} EfxSceneColorElement;
SYSTEM_DATA_ASSERT_SIZE(EfxSceneColorElement, 0x228);

/* Kind 0xd6, fog: stride 0x200 (EfxNode_Initialize.c:117). */
typedef struct EfxFogElement {
    EfxElement base;                 /* 0x000 */
    EfxElementRgba color;            /* 0x1f8 resource +0x50 colour curve (FogEffect.c:56-57); channels doubled and clamped (:59-74); fog colour and alpha (:76) */
    s32 density;                     /* 0x1fc resource +0x94 curve >> 12 (asr), clamped to 0x7f (FogEffect.c:77-80); density table (:86-90) */
} EfxFogElement;
SYSTEM_DATA_ASSERT_SIZE(EfxFogElement, 0x200);

/* Kind 0xf, ribbon: stride 0x4a8 (EfxNode_Initialize.c:118). */
#define EFX_RIBBON_HISTORY_COUNT 0x80 /* EfxElement_InitializeRibbonSegments.c:19; EfxElement_UpdatePositionHistoryAndChannels.c:30-35,45 */
typedef struct EfxRibbonElement {
    EfxElement base;                 /* 0x000 */
    EfxElementVec4 drawPosition;     /* 0x1f8 resource +0x50 curve (EfxElement_UpdatePositionHistoryAndChannels.c:21-22), transformed (:24-27), copied to currentPosition (:30); x, y signed to history samples (:37-38); z EfxElement_DrawRibbonSegments.c:142-143 */
    u8 unk_208[4];                   /* 0x208 */
    s32 depthSortOffset;             /* 0x20c resource +0xc8 curve (EfxElement_UpdatePositionHistoryAndChannels.c:53); EfxElement_DrawRibbonSegments.c:144,230 */
    s16 halfWidths[3];               /* 0x210 start, middle, end: curves << 5 (EfxElement_UpdatePositionHistoryAndChannels.c:56-58); read signed EfxElement_DrawRibbonSegments.c:69-71 */
    u8 unk_216[2];                   /* 0x216 */
    EfxElementTextureOffset componentTextureOffsets[2]; /* 0x218 EfxElement_InitializeRibbonSegments.c:30-36; EfxElement_DrawRibbonSegments.c:176-177,240 */
    s16 positionHistoryX[EFX_RIBBON_HISTORY_COUNT]; /* 0x228 newest first, shifted each update (EfxElement_UpdatePositionHistoryAndChannels.c:30-35); EfxElement_InitializeRibbonSegments.c:14-19 */
    s16 positionHistoryY[EFX_RIBBON_HISTORY_COUNT]; /* 0x328 same loops */
    s16 ribbonPointX[0x20];          /* 0x428 resource +0x2b8 points used (EfxElement_InitializeRibbonSegments.c:20-25); 0x20 is the room up to ribbonPointY, not a bound in code */
    s16 ribbonPointY[0x20];          /* 0x468 same loops; 0x20 is the room up to the stride */
} EfxRibbonElement;
SYSTEM_DATA_ASSERT_SIZE(EfxRibbonElement, 0x4a8);

/* Kind 0x10, dual-screen 3D: stride 0x214 (EfxNode_Initialize.c:119). */
typedef struct EfxDualScreen3DElement {
    EfxElement base;                 /* 0x000 */
    EfxElementVec4 translation;      /* 0x1f8 resource +0x10c curve (EfxElement_UpdateDualScreen3DState.c:25), transformed (:27-29), copied to currentPosition (:32); x, y, z to DualScreen3D_SetTransform (:53-56) and MTX_TransApply44 (EfxElement_DrawTransformed3DQuad.c:72) */
    s32 depthSortOffset;             /* 0x208 resource +0xfc curve (EfxElement_UpdateDualScreen3DState.c:45, :57); EfxElement_DrawTransformed3DQuad.c:77 */
    s32 captureBlendCoefficientA;    /* 0x20c EfxElement_InitializeDualScreen3D.c:9; EfxElement_UpdateDualScreen3DState.c:46, :59 */
    s32 captureBlendCoefficientB;    /* 0x210 EfxElement_InitializeDualScreen3D.c:10; EfxElement_UpdateDualScreen3DState.c:47, :59 */
} EfxDualScreen3DElement;
SYSTEM_DATA_ASSERT_SIZE(EfxDualScreen3DElement, 0x214);

s32 EfxElement_InitializeCommonState(EfxElement *element, struct EfxNode *node, s32 emissionInputFx12);
s32 EfxElement_InitializeBg3(EfxBg3Element *element, struct EfxNode *node, s32 emissionInputFx12);
s32 EfxElement_InitializeDualScreen3D(EfxDualScreen3DElement *element, struct EfxNode *node, s32 emissionInputFx12);
s32 EfxElement_InitializeOamSprites(EfxOamSpriteElement *element, struct EfxNode *node, s32 emissionInputFx12);
s32 EfxElement_InitializeRibbonSegments(EfxRibbonElement *element, struct EfxNode *node, s32 emissionInputFx12);

void EfxNode_ProcessActivationSlots(s32 activationMode, EfxElement *element);

s32 EfxElement_UpdateCommonState(EfxElement *element, struct EfxNode *node, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateBg3(EfxBg3Element *element, struct EfxNode *node, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateDualScreen3D(EfxDualScreen3DElement *element, struct EfxNode *node, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateFog(EfxFogElement *effect, struct EfxNode *node, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateMesh(EfxMeshElement *element, struct EfxNode *node, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateOamSprites(EfxOamSpriteElement *element, struct EfxNode *node, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateRibbonSegments(EfxRibbonElement *element, struct EfxNode *node, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateSprite(EfxSpriteElement *element, struct EfxNode *node, s32 evaluationIncrementFx12);
s32 EfxElement_UpdateWithTransformedPosition(EfxOrthographicElement *element, struct EfxNode *node, s32 evaluationIncrementFx12);
s32 BattleEffect_UpdateActorColorAndTransforms(EfxActorPaletteElement *element, struct EfxNode *node, s32 evaluationIncrementFx12);

void EfxElement_DrawByKind(EfxElement *element, struct EfxNode *nodeContext);
void EfxElement_DrawSpriteResource(EfxSpriteElement *element, struct EfxNode *node);
void EfxElement_DrawMeshComponents(EfxMeshElement *element);
void EfxElement_DrawOrthographicComponents(EfxOrthographicElement *element);
void EfxElement_DrawOamSprites(EfxOamSpriteElement *element);
void EfxElement_ApplyBg3BlendAndQueueAffine(EfxBg3Element *element);
void EfxElement_DrawRibbonSegments(EfxRibbonElement *element);
void EfxElement_DrawTransformed3DQuad(EfxDualScreen3DElement *element);
void BattleEffect_NoopDraw(void);
void EfxElement_NoopSceneColorDraw(void);
void Fog_NoopDraw(void);

#endif
