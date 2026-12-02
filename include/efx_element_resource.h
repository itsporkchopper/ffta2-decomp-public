#ifndef FFTA2_EFX_ELEMENT_RESOURCE_H
#define FFTA2_EFX_ELEMENT_RESOURCE_H

#include "types.h"
#include "assert_size.h"
#include "efx_curve.h"

/*
 * The effect element resource record (docs/formats/efx.md "Element record
 * (0xa00)"): what an element plays, as the node resource is what a node
 * plays. File references are src/main/ files unless a path is given.
 *
 * Storage: a 0xa00 chunk's record, copied whole into a Mem_AllocByCategory
 * block of the payload size (EfxElementResource_Copy.c:12-14,
 * EfxElementResource_Allocate.c:21) or bound in place
 * (EfxElementResource_Bind.c:10-13), then relocated by kind
 * (EfxElementResource_RelocateByKind.c:18-30). Its pointer lives in the
 * 128-slot element table (EfxElementResource_InitTable.c:8-9,
 * EfxElementResource_Allocate.c:25,30), in node +0xf0 (EfxNode_Initialize.c:100)
 * and in element +0x10 (EfxElement_InitializeCommonState.c:25); both
 * fields are EfxElementResource *.
 *
 * The allocation is the chunk's payload size, so no record size is in the
 * code. Each struct below is sized to the end its relocator returns:
 * EfxElementResource is the part every kind shares
 * (EfxElementResource_RelocateBaseChannels.c:12; kind 0 is just that), and
 * each kind with a relocator has its own record, EfxElementResource then the
 * kind's tail from 0x50. The same tail offset means different things in
 * different kinds. Kinds 1, 3, 4 and 6-12 have no relocator
 * (EfxElementResource_RelocateByKind.c:31-32).
 *
 * A field is named only where a cited line shows what the code does with it;
 * the others are unk_XX. "chan" curves are evaluated by Curve_EvaluateChannel
 * (fx12), "lin" curves by Curve_EvaluateLinearIntegerChannel; both are
 * EfxCurve.
 */

#define EFX_ELEMENT_RESOURCE_TABLE_SLOTS 0x80 /* EfxElementResource_InitTable.c:8 (0x200 bytes); EfxElementResource_Allocate.c:30; EfxElementResource_ClearTable.c:19 */

/* kind (0x44) values with a relocator: EfxElementResource_RelocateByKind.c:19-30 */
#define EFX_ELEMENT_KIND_MOTION 0
#define EFX_ELEMENT_KIND_SPRITE 2
#define EFX_ELEMENT_KIND_MESH 5
#define EFX_ELEMENT_KIND_OAM_SPRITE 0xd
#define EFX_ELEMENT_KIND_BG3 0xe
#define EFX_ELEMENT_KIND_RIBBON 0xf
#define EFX_ELEMENT_KIND_DUAL_SCREEN_3D 0x10
#define EFX_ELEMENT_KIND_ORTHOGRAPHIC 0xa2
#define EFX_ELEMENT_KIND_HBLANK_WAVE 0xd2
#define EFX_ELEMENT_KIND_ACTOR_PALETTE 0xd4
#define EFX_ELEMENT_KIND_SCENE_COLOR 0xd5
#define EFX_ELEMENT_KIND_FOG 0xd6
#define EFX_ELEMENT_KIND_NO_MOTION_MIN 0xa0 /* kinds >= this skip the motion integration (EfxElement_UpdateCommonState.c:43) */

/* ------------------------------------------------------------------------ */
/* Shared part                                                              */
/* ------------------------------------------------------------------------ */

typedef struct EfxElementResource {
    EfxCurve motionChannel0;         /* 0x00 chan, times the node's motion value 0 (EfxElement_UpdateCommonState.c:44); relocated EfxElementResource_RelocateBaseChannels.c:8 */
    EfxCurve motionChannel1;         /* 0x10 chan, plus motion value 1 (EfxElement_UpdateCommonState.c:47); EfxElementResource_RelocateBaseChannels.c:9 */
    EfxCurve motionChannel2;         /* 0x20 chan, plus motion value 2 (EfxElement_UpdateCommonState.c:46); EfxElementResource_RelocateBaseChannels.c:10 */
    EfxCurve drawControlValue;       /* 0x30 lin: value for the draw control code (EfxElement_DrawSpriteResource.c:74; EfxElement_DrawMeshComponents.c:177); alpha percentage: sprite when the code is non-zero (EfxElement_UpdateSpriteCurvesAndTransform.c:36-39), mesh always (EfxElement_UpdateMeshCurvesAndTransform.c:37-38); EfxElementResource_RelocateBaseChannels.c:11 */
    u16 evaluationModulus;           /* 0x40 with wrapEvaluationIndex: evaluationIndex = ticks mod this (EfxElement_UpdateCommonState.c:38-39) */
    u16 id;                          /* 0x42 element table slot (EfxElementResource_Allocate.c:24; EfxElementResource_Bind.c:12) */
    u8 kind;                         /* 0x44 EFX_ELEMENT_KIND_* (EfxElementResource_Allocate.c:23; EfxElementResource_Bind.c:11; EfxElementResource_RelocateByKind.c:18; EfxElement_InitializeCommonState.c:125; EfxElement_UpdateCommonState.c:43, :91; EfxNode_Initialize.c:107; EfxNode_UpdateFilteredTransformElementsFixedStep.c:23) */
    u8 unk_45[2];                    /* 0x45 */
    u8 wrapEvaluationIndex;          /* 0x47 EfxElement_UpdateCommonState.c:38 */
    u8 rotationOrder;                /* 0x48 Mtx_BuildFromRotation order (EfxElement_UpdateSpriteCurvesAndTransform.c:58; EfxElement_UpdateMeshCurvesAndTransform.c:40; EfxElement_DrawSpriteResource.c:73) */
    /* 0x49 flags */
    u8 unk_49_0 : 1;                 /* 0x49 bit 0 */
    u8 inheritNodeColor : 1;         /* 0x49 bit 1: colorModulation = the node's colour, else identity (EfxElement_InitializeCommonState.c:116) */
    u8 multiplyBaseScale : 1;        /* 0x49 bit 2 EfxElement_UpdateSpriteCurvesAndTransform.c:55; EfxElement_UpdateMeshCurvesAndTransform.c:28; EfxElement_EvaluateBg3Curves.c:36; EfxElement_UpdateOamSpriteCurves.c:43; EfxElement_UpdateDualScreen3DState.c:38 */
    u8 addBaseRotation : 1;          /* 0x49 bit 3 EfxElement_UpdateSpriteCurvesAndTransform.c:46; EfxElement_UpdateMeshCurvesAndTransform.c:25; EfxElement_EvaluateBg3Curves.c:33; EfxElement_UpdateOamSpriteCurves.c:38; EfxElement_UpdateDualScreen3DState.c:35 */
    u8 unk_49_4 : 1;                 /* 0x49 bit 4 */
    u8 drawControlCode : 3;          /* 0x49 bits 5-7 EfxElement_UpdateSpriteCurvesAndTransform.c:36; EfxElement_DrawSpriteResource.c:67, :76; EfxElement_DrawMeshComponents.c:180 */
    /* 0x4a flags 2 */
    u8 skipPointTableTransform : 2;  /* 0x4a bits 0-1, point-table nodes: non-zero = identity emission matrix, the sampled point not transformed (EfxNode_EvaluatePointTableEmission.c:125-127) */
    u8 transformMode : 3;            /* 0x4a bits 2-4, per kind: sprite camera axes (EfxElement_DrawSpriteResource.c:70); mesh transform mode (EfxElement_UpdateMeshCurvesAndTransform.c:47, :51; EfxElement_DrawMeshComponents.c:63, :68) */
    u8 unk_4a_5 : 3;                 /* 0x4a bits 5-7 */
    /* 0x4b flags 3 */
    u8 unk_4b_0 : 1;                 /* 0x4b bit 0 */
    u8 skipMatrixScale : 1;          /* 0x4b bit 1 mesh: no MTX_ScaleApply44 (EfxElement_UpdateMeshCurvesAndTransform.c:61) */
    u8 unk_4b_2 : 1;                 /* 0x4b bit 2 */
    u8 createKeyedTransform : 1;     /* 0x4b bit 3 create a transform keyed to the element (EfxElement_InitializeCommonState.c:36), released with it (EfxElement_Release.c:15) */
    u8 unk_4b_4 : 4;                 /* 0x4b bits 4-7 */
    u8 unk_4c;                       /* 0x4c */
    u8 drawSkipPeriod;               /* 0x4d non-zero: skip one draw in 2N (EfxElement_DrawByKind.c:5-8) */
    u8 usePositionCurve;             /* 0x4e kind 2 only: 1 = relocate and evaluate EfxSpriteElementResource.position (EfxElementResource_RelocateSpriteCurves.c:20-22; EfxElement_UpdateSpriteCurvesAndTransform.c:20) */
    u8 unk_4f;                       /* 0x4f */
} EfxElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxElementResource, 0x50); /* EfxElementResource_RelocateBaseChannels.c:12; kind 0 ends here (EfxElementResource_RelocateByKind.c:19) */

typedef struct {
    EfxElementResource **resources;
} EfxElementResourceTableView;
SYSTEM_DATA_ASSERT_SIZE(EfxElementResourceTableView, 4);
extern EfxElementResourceTableView *gEfxCurrentElementResourceTableSlot;

/* ------------------------------------------------------------------------ */
/* Component block (kinds 5, 0xa2, 0xf)                                      */
/* ------------------------------------------------------------------------ */

/* One textured or meshed part of an element: src/ov000/EfxElementResource_RelocateComponentBlock.c:11-19,
 * src/ov000/EfxElementResource_ResolveComponentReferences.c. */
#define EFX_ELEMENT_COMPONENT_NONE 0     /* kind (0x88) values: src/ov000/EfxElementResource_ResolveComponentReferences.c:7-41 */
#define EFX_ELEMENT_COMPONENT_MESH 1
#define EFX_ELEMENT_COMPONENT_TEXTURE 2
#define EFX_ELEMENT_COMPONENT_SPRITE 3

typedef struct EfxElementComponentResource {
    EfxCurveVector textureCoordinates; /* 0x00 relocated as one vector (src/ov000/EfxElementResource_RelocateComponentBlock.c:11); mesh: components[0] / [1] are the U / V parameters (EfxElement_DrawMeshComponents.c:135-136); ortho and ribbon evaluate the vector (EfxElement_DrawOrthographicComponents.c:403; EfxElement_DrawRibbonSegments.c:173) */
    EfxCurveColor color;             /* 0x34 src/ov000/EfxElementResource_RelocateComponentBlock.c:12; EfxElement_DrawMeshComponents.c:132; EfxElement_DrawOrthographicComponents.c:332; EfxElement_DrawRibbonSegments.c:94 */
    EfxCurve value;                  /* 0x78 chan (src/ov000/EfxElementResource_RelocateComponentBlock.c:13): mesh per-component draw value (EfxElement_DrawMeshComponents.c:139); ribbon texture U step scale (EfxElement_DrawRibbonSegments.c:167) */
    u8 kind;                         /* 0x88 EFX_ELEMENT_COMPONENT_* (src/ov000/EfxElementResource_ResolveComponentReferences.c:7; src/ov000/EfxElementResource_GetComponentTextureData.c:23; EfxElement_DrawMeshComponents.c:86-91; EfxElement_DrawOrthographicComponents.c:155; EfxElement_DrawRibbonSegments.c:100) */
    u8 meshNumber;                   /* 0x89 kind 1: key (0, 0x54, n) (src/ov000/EfxElementResource_ResolveComponentReferences.c:12-13) */
    u8 textureNumber;                /* 0x8a kind 2: key (0, 0x52, n) (src/ov000/EfxElementResource_ResolveComponentReferences.c:19-20) */
    u8 secondTextureNumber;          /* 0x8b kind 2: bit 7 set = key (0, 0x53, bits 0-6), else (0, 0x52, n) (src/ov000/EfxElementResource_ResolveComponentReferences.c:22-26) */
    u8 unk_8c;                       /* 0x8c */
    u8 spriteNumber;                 /* 0x8d kind 3: key (0, 0x50, n) (src/ov000/EfxElementResource_ResolveComponentReferences.c:33-34) */
    u8 spriteSequenceNumber;         /* 0x8e kind 3: key (0, 0x51, n) (src/ov000/EfxElementResource_ResolveComponentReferences.c:36-37) */
    u8 unk_8f;                       /* 0x8f copied to the mesh draw parameters (EfxElement_DrawMeshComponents.c:90) */
    u8 unk_90;                       /* 0x90 */
    s8 vertexColorMode;              /* 0x91 EfxElement_DrawMeshComponents.c:128; cleared at relocation when unk_92_4 is 0 (src/ov000/EfxElementResource_RelocateComponentBlock.c:15-17) */
    /* 0x92 component flags */
    u16 drawControlCode : 3;         /* 0x92 bits 0-2, mesh (EfxElement_DrawMeshComponents.c:130) */
    u16 swapTextureCoordinatePairs : 1; /* 0x92 bit 3 EfxElement_DrawMeshComponents.c:89 */
    u16 unk_92_4 : 2;                /* 0x92 bits 4-5 0 clears vertexColorMode (src/ov000/EfxElementResource_RelocateComponentBlock.c:15); copied to the mesh draw parameters (EfxElement_DrawMeshComponents.c:127) */
    u16 loopSprite : 1;              /* 0x92 bit 6 sprite frame and sequence lookups wrap (src/ov000/EfxElementResource_GetComponentTextureData.c:54, :58) */
    u16 constantColor : 1;           /* 0x92 bit 7 EfxElement_DrawMeshComponents.c:131 */
    u16 unk_92_8 : 1;                /* 0x92 bit 8 copied to the mesh draw parameters (EfxElement_DrawMeshComponents.c:126) */
    u16 unk_92_9 : 7;                /* 0x92 bits 9-15 */
    s32 unk_94;                      /* 0x94 copied to the mesh draw parameters (EfxElement_DrawMeshComponents.c:129) */
    u8 *meshResource;                /* 0x98 written at relocation (src/ov000/EfxElementResource_ResolveComponentReferences.c:11-13); src/ov000/EfxElementResource_GetComponentTextureData.c:27; EfxElement_DrawMeshComponents.c:98 */
    u8 *textureResource;             /* 0x9c src/ov000/EfxElementResource_ResolveComponentReferences.c:17-20; src/ov000/EfxElementResource_GetComponentTextureData.c:41 */
    u8 *secondTextureResource;       /* 0xa0 src/ov000/EfxElementResource_ResolveComponentReferences.c:18, :24, :26; no reader found */
    u8 *spriteResource;              /* 0xa4 src/ov000/EfxElementResource_ResolveComponentReferences.c:31, :34; src/ov000/EfxElementResource_GetComponentTextureData.c:52, :58, :60 */
    u8 *spriteSequenceResource;      /* 0xa8 src/ov000/EfxElementResource_ResolveComponentReferences.c:32, :37; src/ov000/EfxElementResource_GetComponentTextureData.c:53-54 */
    s32 randomUOffsetBound;          /* 0xac non-zero: Rand_NextBelow bound of the element's texture U offset (EfxElement_InitializeMesh.c:22, :30-31; EfxElement_InitializeRandomizedState.c:19, :27-28; EfxElement_InitializeRibbonSegments.c:30-31) */
    s32 randomVOffsetBound;          /* 0xb0 EfxElement_InitializeMesh.c:23, :32-33; EfxElement_InitializeRandomizedState.c:21, :29-30; EfxElement_InitializeRibbonSegments.c:32-33 */
    s32 textureRepeatSelector;       /* 0xb4 0, 1, 4, 5 map to GX repeat modes (Efx_DrawTexturedMeshResource.c:122; EfxElement_DrawOrthographicComponents.c:180, :220; EfxElement_DrawRibbonSegments.c:157-160) */
    u8 unk_b8[0x10];                 /* 0xb8 */
    EfxCurve unk_c8;                 /* 0xc8 lin, relocated (src/ov000/EfxElementResource_RelocateComponentBlock.c:14); no reader found */
} EfxElementComponentResource;
SYSTEM_DATA_ASSERT_SIZE(EfxElementComponentResource, 0xd8); /* src/ov000/EfxElementResource_RelocateComponentBlock.c:19 */

typedef struct EfxComponentTextureDescriptor {
    u32 textureByteOffset, paletteByteOffset;
    u8 textureFormat, textureWidthExponent, textureHeightExponent;
    u8 padding;
} EfxComponentTextureDescriptor;
SYSTEM_DATA_ASSERT_SIZE(EfxComponentTextureDescriptor, 0xc);

typedef struct EfxComponentUvMapping {
    u32 textureUOffsetFx12, textureVOffsetFx12, textureUSpanFx12;
} EfxComponentUvMapping;
SYSTEM_DATA_ASSERT_SIZE(EfxComponentUvMapping, 0xc);

typedef struct EfxComponentUvMappingSlot {
    EfxComponentUvMapping mapping;
    u32 padding;
} EfxComponentUvMappingSlot;
SYSTEM_DATA_ASSERT_SIZE(EfxComponentUvMappingSlot, 0x10);

/* Sprite components require UV output storage. */
void *EfxElementResource_GetComponentTextureData(EfxElementComponentResource *componentResource,
    EfxComponentTextureDescriptor *textureDescriptorOut, EfxComponentUvMapping *uvMappingOut, s32 playbackPosition);
void Efx_GetSpriteFrameTextureInfo(const void *spriteResource, const void *frameRecord, EfxComponentTextureDescriptor *textureInfoOut);

/* ------------------------------------------------------------------------ */
/* Per-kind records                                                          */
/* ------------------------------------------------------------------------ */

/* Kind 2, sprite: EfxElementResource_RelocateSpriteCurves.c:12-24. */
typedef struct EfxSpriteElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveColor color;             /* 0x050 EfxElementResource_RelocateSpriteCurves.c:13; EfxElement_UpdateSpriteCurvesAndTransform.c:30 */
    EfxCurveVector rotation;         /* 0x094 EfxElementResource_RelocateSpriteCurves.c:14; EfxElement_UpdateSpriteCurvesAndTransform.c:44 */
    EfxCurveVector scale;            /* 0x0c8 EfxElementResource_RelocateSpriteCurves.c:15; EfxElement_UpdateSpriteCurvesAndTransform.c:53 */
    EfxCurve drawSortDepthBias;      /* 0x0fc lin (EfxElementResource_RelocateSpriteCurves.c:16; EfxElement_UpdateSpriteCurvesAndTransform.c:27) */
    u8 unk_10c[0x10];                /* 0x10c not relocated */
    EfxCurve unk_11c;                /* 0x11c lin, relocated (EfxElementResource_RelocateSpriteCurves.c:17); no reader found */
    union {
        u16 flags;                   /* 0x12c whole halfword; its readers use the bits below (EfxElement_UpdateSprite.c:7 bit 11; EfxElement_UpdateSpriteCurvesAndTransform.c:43 bit 5) */
        struct {
            u16 unk_12c_0 : 2;                   /* bits 0-1 */
            u16 releaseWhenFrameUnavailable : 1; /* bit 2 EfxElement_InitializeSprite.c:121; EfxElement_DrawSpriteResource.c:98 */
            u16 loopPlayback : 1;                /* bit 3 wrap the frame index (EfxElement_InitializeSprite.c:121, :124; EfxElement_DrawSpriteResource.c:96-97) */
            u16 unk_12c_4 : 1;                   /* bit 4 */
            u16 alignRotationToMotion : 1;       /* bit 5 rotation from the motion direction instead of the rotation curve (EfxElement_DrawSpriteResource.c:46; EfxElement_UpdateSpriteCurvesAndTransform.c:43) */
            u16 flipXMode : 2;                   /* bits 6-7 at creation: 1 random, 2 alternate (EfxElement_InitializeSprite.c:59, :65) */
            u16 flipYMode : 2;                   /* bits 8-9 EfxElement_InitializeSprite.c:62, :69 */
            u16 randomInitialFrame : 1;          /* bit 10 EfxElement_InitializeSprite.c:73 */
            u16 frameFromTick : 1;               /* bit 11 EfxElement_DrawSpriteResource.c:80; EfxElement_UpdateSprite.c:7 */
            u16 initialFrameFromEmissionIndex : 1; /* bit 12 EfxElement_InitializeSprite.c:90 */
            u16 unk_12c_13 : 1;                  /* bit 13 copied to the frame draw parameters (EfxElement_DrawSpriteResource.c:93, :113) */
            u16 randomColorStart : 1;            /* bit 14 EfxElement_InitializeSprite.c:114 */
            u16 unk_12c_15 : 1;                  /* bit 15 */
        };
    };
    u16 unk_12e;                     /* 0x12e */
    u8 spriteNumber;                 /* 0x130 key (0, 0x50, n) (EfxElementResource_RelocateSpriteCurves.c:18); 0 = no draw (EfxElement_DrawSpriteResource.c:45) */
    u8 spriteSequenceNumber;         /* 0x131 key (0, 0x51, n) (EfxElementResource_RelocateSpriteCurves.c:19); 0 = no sequence (EfxElement_InitializeSprite.c:74, :91; EfxElement_DrawSpriteResource.c:79) */
    u16 colorStartRange;             /* 0x132 random colour curve start bound (EfxElement_InitializeSprite.c:115) */
    u8 *spriteResource;              /* 0x134 written at relocation (EfxElementResource_RelocateSpriteCurves.c:18); EfxElement_InitializeSprite.c:75, :92; EfxElement_DrawSpriteResource.c:96, :116 */
    u8 *spriteSequenceResource;      /* 0x138 EfxElementResource_RelocateSpriteCurves.c:19; EfxElement_InitializeSprite.c:77, :94; EfxElement_DrawSpriteResource.c:102 */
    EfxCurveVector position;         /* 0x13c relocated and evaluated when base.usePositionCurve is 1 (EfxElementResource_RelocateSpriteCurves.c:22; EfxElement_UpdateSpriteCurvesAndTransform.c:23) */
    u8 fixedDepthFlags;              /* 0x170 whole byte, bit 0 fixed depth (EfxElement_DrawSpriteResource.c:91, :111) */
    u8 unk_171[3];                   /* 0x171 */
} EfxSpriteElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxSpriteElementResource, 0x174); /* EfxElementResource_RelocateSpriteCurves.c:24 */

/* Kind 5, mesh: EfxElementResource_RelocateAndResolveReferences.c:18-44. */
#define EFX_MESH_ELEMENT_COMPONENT_COUNT 4 /* EfxElementResource_RelocateAndResolveReferences.c:31; EfxElement_DrawMeshComponents.c:146 */
#define EFX_MESH_ELEMENT_MESH_COUNT 0x20   /* EfxElementResource_RelocateAndResolveReferences.c:43; EfxElement_InitializeMesh.c:56 */
typedef struct EfxMeshElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveColor color;             /* 0x050 EfxElementResource_RelocateAndResolveReferences.c:19; EfxElement_UpdateMeshCurvesAndTransform.c:32 */
    EfxCurveVector rotation;         /* 0x094 EfxElementResource_RelocateAndResolveReferences.c:20; EfxElement_UpdateMeshCurvesAndTransform.c:23 */
    EfxCurveVector scale;            /* 0x0c8 EfxElementResource_RelocateAndResolveReferences.c:21; EfxElement_UpdateMeshCurvesAndTransform.c:26 */
    EfxCurveVector position;         /* 0x0fc EfxElementResource_RelocateAndResolveReferences.c:22; EfxElement_UpdateMeshCurvesAndTransform.c:29 */
    EfxCurve meshSelector;           /* 0x130 chan: mesh index and morph weight (EfxElementResource_RelocateAndResolveReferences.c:23; EfxElement_DrawMeshComponents.c:150-165) */
    EfxCurve drawSortDepthBias;      /* 0x140 lin (EfxElementResource_RelocateAndResolveReferences.c:24; EfxElement_UpdateMeshCurvesAndTransform.c:31) */
    EfxElementComponentResource components[EFX_MESH_ELEMENT_COMPONENT_COUNT]; /* 0x150 EfxElementResource_RelocateAndResolveReferences.c:28; EfxElement_DrawMeshComponents.c:86-139; EfxElement_InitializeMesh.c:22-33 (components 0 and 1) */
    u8 meshNumbers[EFX_MESH_ELEMENT_MESH_COUNT]; /* 0x4b0 key (0, 0x54, n), 0 = none (EfxElementResource_RelocateAndResolveReferences.c:32-40); [n + 1] also read as "interpolate attributes" for morph target n (EfxElement_DrawMeshComponents.c:162) */
    /* 0x4d0 mesh flags */
    u8 unk_4d0_0 : 1;                /* 0x4d0 bit 0 or'd with bit 5 into the draw parameters (EfxElement_DrawMeshComponents.c:69) */
    u8 skipVertexColorInterpolation : 1;      /* 0x4d0 bit 1 EfxElement_DrawMeshComponents.c:70 */
    u8 skipTextureCoordinateInterpolation : 1; /* 0x4d0 bit 2 EfxElement_DrawMeshComponents.c:71 */
    u8 skipDirectionInterpolation : 1;        /* 0x4d0 bit 3 EfxElement_DrawMeshComponents.c:72 */
    u8 randomMesh : 1;               /* 0x4d0 bit 4 mesh picked at creation below randomMeshBound, used for every mesh component (EfxElement_InitializeMesh.c:41-45; EfxElement_DrawMeshComponents.c:96-97, :148) */
    u8 unk_4d0_5 : 1;                /* 0x4d0 bit 5 EfxElement_DrawMeshComponents.c:69 */
    u8 useComponentTextureCoordinateScaling : 1; /* 0x4d0 bit 6 EfxElement_DrawMeshComponents.c:73 */
    u8 useInterpolationWeightUvScaling : 1;   /* 0x4d0 bit 7 EfxElement_DrawMeshComponents.c:74 */
    u8 randomMeshBound;              /* 0x4d1 EfxElement_InitializeMesh.c:42-45 */
    u8 unk_4d2;                      /* 0x4d2 */
    /* 0x4d3 */
    u8 advancePolygonIdPerComponent : 1; /* 0x4d3 bit 0 EfxElement_DrawMeshComponents.c:79 */
    u8 fixedMeshTranslationZ : 1;    /* 0x4d3 bit 1 EfxElement_DrawMeshComponents.c:80 */
    u8 unk_4d3_2 : 6;                /* 0x4d3 bits 2-7 */
    u8 unk_4d4[0xc];                 /* 0x4d4 */
    u8 *meshResources[EFX_MESH_ELEMENT_MESH_COUNT]; /* 0x4e0 written at relocation (EfxElementResource_RelocateAndResolveReferences.c:36-39); EfxElement_InitializeMesh.c:46, :50; EfxElement_DrawMeshComponents.c:64, :97, :159-163 ([n + 1] is the morph target), :188 */
} EfxMeshElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxMeshElementResource, 0x560); /* EfxElementResource_RelocateAndResolveReferences.c:44 */

/* Kind 0xa2, orthographic components: EfxElementResource_RelocateOrthographicComponentCurves.c:14-27.
 * Per component i: quadPosition[i], quadRotation[i], quadScale[i],
 * textureScale[i] and components[i] (EfxElement_DrawOrthographicComponents.c:251-403). */
#define EFX_ORTHOGRAPHIC_ELEMENT_COMPONENT_COUNT 2 /* EfxElementResource_RelocateOrthographicComponentCurves.c:26 */
typedef struct EfxOrthographicElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveColor color;             /* 0x050 EfxElementResource_RelocateOrthographicComponentCurves.c:15; EfxElement_DrawOrthographicComponents.c:108 */
    EfxCurveVector quadPosition[EFX_ORTHOGRAPHIC_ELEMENT_COMPONENT_COUNT]; /* 0x094 quad translation x, y (EfxElementResource_RelocateOrthographicComponentCurves.c:19; EfxElement_DrawOrthographicComponents.c:252-260) */
    EfxCurve quadRotation[EFX_ORTHOGRAPHIC_ELEMENT_COMPONENT_COUNT]; /* 0x0fc chan, z angle (EfxElementResource_RelocateOrthographicComponentCurves.c:20; EfxElement_DrawOrthographicComponents.c:278, :302, :342) */
    EfxCurveVector quadScale[EFX_ORTHOGRAPHIC_ELEMENT_COMPONENT_COUNT]; /* 0x11c EfxElementResource_RelocateOrthographicComponentCurves.c:21; MTX_Scale33_ / MTX_ScaleApply33 (EfxElement_DrawOrthographicComponents.c:283-284, :306-307, :311-312) */
    EfxCurveVector textureScale[EFX_ORTHOGRAPHIC_ELEMENT_COMPONENT_COUNT]; /* 0x184 x U, y V scale (EfxElementResource_RelocateOrthographicComponentCurves.c:22; EfxElement_DrawOrthographicComponents.c:347-353, :389-394) */
    EfxElementComponentResource components[EFX_ORTHOGRAPHIC_ELEMENT_COMPONENT_COUNT]; /* 0x1ec EfxElementResource_RelocateOrthographicComponentCurves.c:23; EfxElement_DrawOrthographicComponents.c:155, :171, :180, :332; EfxElement_InitializeRandomizedState.c:19-30 */
    u8 unk_39c[0x10];                /* 0x39c */
    u8 projectionLayer;              /* 0x3ac EfxElement_DrawOrthographicComponents.c:107 */
    u8 unk_3ad[3];                   /* 0x3ad */
} EfxOrthographicElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxOrthographicElementResource, 0x3b0); /* EfxElementResource_RelocateOrthographicComponentCurves.c:27 */

/* Kind 0xd, OAM sprites: EfxElementResource_RelocateOamSpriteChannels.c:12-21. */
typedef struct EfxOamSpriteElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveColor color;             /* 0x050 EfxElementResource_RelocateOamSpriteChannels.c:13; EfxElement_UpdateOamSpriteCurves.c:65 */
    EfxCurveVector position;         /* 0x094 EfxElementResource_RelocateOamSpriteChannels.c:14; EfxElement_UpdateOamSpriteCurves.c:27 */
    EfxCurveVector rotation;         /* 0x0c8 EfxElementResource_RelocateOamSpriteChannels.c:15; EfxElement_UpdateOamSpriteCurves.c:36 */
    EfxCurveVector scale;            /* 0x0fc EfxElementResource_RelocateOamSpriteChannels.c:16; EfxElement_UpdateOamSpriteCurves.c:41 */
    EfxCurve blendCoefficientA;      /* 0x130 lin, clamped 0-0x10 (EfxElementResource_RelocateOamSpriteChannels.c:17; EfxElement_UpdateOamSpriteCurves.c:47-54) */
    EfxCurve blendCoefficientB;      /* 0x140 lin (EfxElementResource_RelocateOamSpriteChannels.c:18; EfxElement_UpdateOamSpriteCurves.c:56-63) */
    u8 paletteNumber;                /* 0x150 key (0, 0x5b, n) (EfxElementResource_RelocateOamSpriteChannels.c:19); 0 = no draw (EfxElementOamSprites.c:51) */
    u8 oamSpriteNumber;              /* 0x151 key (0, 0x5c, n) (EfxElementResource_RelocateOamSpriteChannels.c:20); 0 = no draw (EfxElementOamSprites.c:51) */
    u8 frameNumber;                  /* 0x152 1-based frame (EfxElement_InitializeOamSprites.c:24; EfxElement_UpdateOamSpriteCurves.c:75) */
    u8 unk_153;                      /* 0x153 */
    u8 *paletteResource;             /* 0x154 written at relocation (EfxElementResource_RelocateOamSpriteChannels.c:19); Color_ModulateBgr555AndQueueTransfer (EfxElement_UpdateOamSpriteCurves.c:74) */
    u8 *oamSpriteResource;           /* 0x158 EfxElementResource_RelocateOamSpriteChannels.c:20; +0x14 frames (EfxElement_InitializeOamSprites.c:24; EfxElement_UpdateOamSpriteCurves.c:75; EfxElementOamSprites.c:61) */
} EfxOamSpriteElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxOamSpriteElementResource, 0x15c); /* EfxElementResource_RelocateOamSpriteChannels.c:21 */

/* Kind 0xe, BG3: EfxElementResource_RelocateBg3Curves.c:12-20. */
typedef struct EfxBg3ElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveColor color;             /* 0x050 palette colour, read when the BG3 resource's +0x18 is 8 (EfxElementResource_RelocateBg3Curves.c:13; EfxElement_EvaluateBg3Curves.c:53-54) */
    EfxCurveVector position;         /* 0x094 EfxElementResource_RelocateBg3Curves.c:14; EfxElement_EvaluateBg3Curves.c:22 */
    EfxCurveVector rotation;         /* 0x0c8 EfxElementResource_RelocateBg3Curves.c:15; EfxElement_EvaluateBg3Curves.c:31 */
    EfxCurveVector scale;            /* 0x0fc EfxElementResource_RelocateBg3Curves.c:16; EfxElement_EvaluateBg3Curves.c:34 */
    EfxCurve blendCoefficientA;      /* 0x130 lin (EfxElementResource_RelocateBg3Curves.c:17; EfxElement_EvaluateBg3Curves.c:37) */
    EfxCurve blendCoefficientB;      /* 0x140 lin (EfxElementResource_RelocateBg3Curves.c:18; EfxElement_EvaluateBg3Curves.c:44) */
    u8 bg3Number;                    /* 0x150 key (0, 0x5d, n) (EfxElementResource_RelocateBg3Curves.c:19); 0 = no affine update (EfxElement_ApplyBg3BlendAndQueueAffine.c:37) */
    u8 unk_151[3];                   /* 0x151 */
    u8 *bg3Resource;                 /* 0x154 written at relocation (EfxElementResource_RelocateBg3Curves.c:19); EfxElement_InitializeBg3.c:18, :29; EfxElement_EvaluateBg3Curves.c:52, :60; EfxElement_ApplyBg3BlendAndQueueAffine.c:56; EfxElement_QueueMainBg3TilemapClear.c:8 */
} EfxBg3ElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxBg3ElementResource, 0x158); /* EfxElementResource_RelocateBg3Curves.c:20 */

/* Kind 0xd2, HBlank wave: EfxElementResource_RelocateHBlankWaveCurves.c:7-11. Also read
 * from the HBlank handler through the saved pointer (GraphicsHBlankEffects.c:95, :50-60). */
typedef struct EfxHBlankElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurve waveAmplitude;          /* 0x050 chan (EfxElementResource_RelocateHBlankWaveCurves.c:8; GraphicsHBlankEffects.c:113) */
    EfxCurve scanlineFrequency;      /* 0x060 chan (EfxElementResource_RelocateHBlankWaveCurves.c:9; GraphicsHBlankEffects.c:114) */
    EfxCurve phaseStep;              /* 0x070 chan (EfxElementResource_RelocateHBlankWaveCurves.c:10; GraphicsHBlankEffects.c:115) */
    u32 offset3D;                    /* 0x080 non-zero: G3X_SetHOffset per line (GraphicsHBlankEffects.c:57) */
    u32 offsetBg1;                   /* 0x084 non-zero: write the offset to 0x4000014 (GraphicsHBlankEffects.c:58) */
    u32 offsetBg2;                   /* 0x088 non-zero: write the offset to 0x4000018 (GraphicsHBlankEffects.c:59) */
    u32 offsetBg3;                   /* 0x08c non-zero: write the offset to 0x4000038 (GraphicsHBlankEffects.c:60) */
} EfxHBlankElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxHBlankElementResource, 0x90); /* EfxElementResource_RelocateHBlankWaveCurves.c:11 */

/* Kind 0xd4, battle actor palette: EfxElementResource_RelocateActorPaletteTransformCurves.c:8-12. */
typedef struct EfxActorPaletteElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveVector actorRotation;    /* 0x050 EfxElementResource_RelocateActorPaletteTransformCurves.c:9; BattleEffectActorPaletteRuntime.c:334 */
    EfxCurveVector actorScale;       /* 0x084 EfxElementResource_RelocateActorPaletteTransformCurves.c:10; BattleEffectActorPaletteRuntime.c:338 */
    EfxCurveColor color;             /* 0x0b8 EfxElementResource_RelocateActorPaletteTransformCurves.c:11; BattleEffectActorPaletteRuntime.c:317 */
    u8 actorSelection;               /* 0x0fc switch BattleEffectActorPaletteRuntime.c:86, :343, :460, :662; == 2 :311 */
    u8 colorApplicationMode;         /* 0x0fd BattleEffectActorPaletteRuntime.c:55, :310, :342, :456 */
    u8 restoreOnRelease : 1;         /* 0x0fe bit 0 BattleEffectActorPaletteRuntime.c:606 */
    u8 colorUpdatesDisabled : 1;     /* 0x0fe bit 1 colour and alpha not updated (BattleEffectActorPaletteRuntime.c:55, :213, :220, :316) */
    u8 unk_fe_2 : 6;                 /* 0x0fe bits 2-7 */
    u8 unk_ff;                       /* 0x0ff */
} EfxActorPaletteElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxActorPaletteElementResource, 0x100); /* EfxElementResource_RelocateActorPaletteTransformCurves.c:12 */

/* Kind 0xd5, scene colour: EfxElementResource_RelocateSceneColorTransformCurves.c:8-12. */
typedef struct EfxSceneColorElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveColor color;             /* 0x050 EfxElementResource_RelocateSceneColorTransformCurves.c:9; EfxElementSceneColor.c:182 */
    EfxCurveVector sceneOffset;      /* 0x094 EfxElementResource_RelocateSceneColorTransformCurves.c:10; EfxElementSceneColor.c:234 */
    EfxCurveVector sceneRoll;        /* 0x0c8 EfxElementResource_RelocateSceneColorTransformCurves.c:11; EfxElementSceneColor.c:248 */
    u8 colorLayerMask;               /* 0x0fc bit 0 layer 0, bit 1 layer 2, bit 2 layer 1 (EfxElementSceneColor.c:205-211, :288-298) */
    u8 colorMode;                    /* 0x0fd EfxElementSceneColor.c:204, :217 */
    u8 restoreLayerColors;           /* 0x0fe save at init, restore at release (EfxElementSceneColor.c:63, :287) */
    u8 colorUpdatesDisabled : 1;     /* 0x0ff bit 0 EfxElementSceneColor.c:73, :181, :287 */
    u8 transformUpdatesDisabled : 1; /* 0x0ff bit 1 EfxElementSceneColor.c:231, :307 */
    u8 unk_ff_2 : 6;                 /* 0x0ff bits 2-7 */
    u8 applyBattleViewTransform;     /* 0x100 Battle_SetDrawViewOffset / Roll (EfxElementSceneColor.c:262) */
    u8 applyProjectionTransform;     /* 0x101 Scene3D_SetProjectionOffsets / Roll (EfxElementSceneColor.c:268) */
    u8 applyLayer1Transform;         /* 0x102 Map_SetLayerOffsets / Rotation of layer 1 (EfxElementSceneColor.c:256) */
    u8 unk_103;                      /* 0x103 */
} EfxSceneColorElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxSceneColorElementResource, 0x104); /* EfxElementResource_RelocateSceneColorTransformCurves.c:12 */

/* Kind 0xd6, fog: EfxElementResource_RelocateFogCurves.c:8-11. */
typedef struct EfxFogElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveColor color;             /* 0x050 EfxElementResource_RelocateFogCurves.c:9; FogEffect.c:56 */
    EfxCurve density;                /* 0x094 chan (EfxElementResource_RelocateFogCurves.c:10; FogEffect.c:77) */
    u8 fogTargets;                   /* 0x0a4 bit 0 layer 0, bit 1 layer 2, bit 2 layer 1, bit 3 actors (FogEffect.c:91-106, :144-153) */
    u8 unk_a5[3];                    /* 0x0a5 */
} EfxFogElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxFogElementResource, 0xa8); /* EfxElementResource_RelocateFogCurves.c:11 */

/* Kind 0xf, ribbon: EfxElementResource_RelocatePositionHistoryChannels.c:13-27. */
#define EFX_RIBBON_ELEMENT_COMPONENT_COUNT 2 /* EfxElementResource_RelocatePositionHistoryChannels.c:26 */
typedef struct EfxRibbonElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveVector position;         /* 0x050 EfxElementResource_RelocatePositionHistoryChannels.c:14; EfxElement_UpdatePositionHistoryAndChannels.c:20 */
    EfxCurveColor color;             /* 0x084 EfxElementResource_RelocatePositionHistoryChannels.c:15; EfxElement_DrawRibbonSegments.c:72 */
    EfxCurve depthSortOffset;        /* 0x0c8 lin (EfxElementResource_RelocatePositionHistoryChannels.c:16; EfxElement_UpdatePositionHistoryAndChannels.c:53) */
    EfxCurve halfWidths[3];          /* 0x0d8 lin, start, middle, end (EfxElementResource_RelocatePositionHistoryChannels.c:19; EfxElement_UpdatePositionHistoryAndChannels.c:56) */
    EfxElementComponentResource components[EFX_RIBBON_ELEMENT_COMPONENT_COUNT]; /* 0x108 EfxElementResource_RelocatePositionHistoryChannels.c:24; EfxElement_DrawRibbonSegments.c:91; EfxElement_InitializeRibbonSegments.c:29 */
    u8 pointCount;                   /* 0x2b8 EfxElement_DrawRibbonSegments.c:68; EfxElement_InitializeRibbonSegments.c:25; EfxElement_UpdatePositionHistoryAndChannels.c:52 */
    u8 historyStride;                /* 0x2b9 position-history samples per point (EfxElement_UpdatePositionHistoryAndChannels.c:44-49) */
    u8 fixedTranslationZ : 1;        /* 0x2ba bit 0 EfxElement_DrawRibbonSegments.c:142, :228 */
    u8 polygonIdPerSegment : 1;      /* 0x2ba bit 1 EfxElement_DrawRibbonSegments.c:92 */
    u8 scaleTextureUStep : 1;        /* 0x2ba bit 2 by the component value curve (EfxElement_DrawRibbonSegments.c:166-167) */
    u8 unk_2ba_3 : 5;                /* 0x2ba bits 3-7 */
    u8 unk_2bb;                      /* 0x2bb */
} EfxRibbonElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxRibbonElementResource, 0x2bc); /* EfxElementResource_RelocatePositionHistoryChannels.c:27 */

/* Kind 0x10, dual-screen 3D: EfxElementResource_RelocateDualScreen3DCurves.c:9-18. */
typedef struct EfxDualScreen3DElementResource {
    EfxElementResource base;         /* 0x000 */
    EfxCurveColor color;             /* 0x050 EfxElementResource_RelocateDualScreen3DCurves.c:10; EfxElement_UpdateDualScreen3DState.c:39 */
    EfxCurveVector rotation;         /* 0x094 EfxElementResource_RelocateDualScreen3DCurves.c:11; EfxElement_UpdateDualScreen3DState.c:33 */
    EfxCurveVector scale;            /* 0x0c8 EfxElementResource_RelocateDualScreen3DCurves.c:12; EfxElement_UpdateDualScreen3DState.c:36 */
    EfxCurve depthSortOffset;        /* 0x0fc lin (EfxElementResource_RelocateDualScreen3DCurves.c:13; EfxElement_UpdateDualScreen3DState.c:45) */
    EfxCurveVector translation;      /* 0x10c EfxElementResource_RelocateDualScreen3DCurves.c:14; EfxElement_UpdateDualScreen3DState.c:24 */
    EfxCurve captureBlendCoefficientA; /* 0x140 lin (EfxElementResource_RelocateDualScreen3DCurves.c:15; EfxElement_UpdateDualScreen3DState.c:46) */
    EfxCurve captureBlendCoefficientB; /* 0x150 lin (EfxElementResource_RelocateDualScreen3DCurves.c:16; EfxElement_UpdateDualScreen3DState.c:47) */
    EfxCurveColor clearColor;        /* 0x160 EfxElementResource_RelocateDualScreen3DCurves.c:17; EfxElement_UpdateDualScreen3DState.c:49 */
    /* 0x1a4 a u32 unit: every reader uses a u32 bit-field */
    u32 drawAsTransformedQuad : 1;   /* 0x1a4 bit 0 draw a transformed quad instead of applying the dual-screen state (EfxElement_UpdateDualScreen3DState.c:48; EfxElement_DrawTransformed3DQuad.c:25; EfxElement_Reset3DRenderState.c:7; EfxElement_InitializeDualScreen3D.c:8) */
    u32 unk_1a4_1 : 31;              /* 0x1a4 bits 1-31 */
} EfxDualScreen3DElementResource;
SYSTEM_DATA_ASSERT_SIZE(EfxDualScreen3DElementResource, 0x1a8); /* EfxElementResource_RelocateDualScreen3DCurves.c:18 */

EfxElementResource *EfxElementResource_Allocate(s32 resourceIndex, s32 kindSelector, s32 payloadBytes);
void EfxElementResource_RelocateByKind(EfxElementResource *resource, s32 relocationDelta);

#endif
