#ifndef EFX_TRANSFORM_ATTACHMENT_H
#define EFX_TRANSFORM_ATTACHMENT_H

#include "efx_element.h"

typedef struct {
    EfxCurveVector position, rotation, scale;
    u16 resourceId;
    u8 pathKind, orientationMode, rotationOrder, positionCompositionMode;
    u16 curvePositionOffset, curvePositionLimit;
    u8 padA6;
    u8 mirrorAttachment;
    u8 padA8;
    s8 attachmentXRotationDegrees[3];
} EfxTransformResourcePrefix;
SYSTEM_DATA_ASSERT_SIZE(EfxTransformResourcePrefix, 0xac);

#define EFX_TRANSFORM_RESOURCE_COUNT 32

typedef struct { EfxTransformResourcePrefix **resources; } EfxTransformResourceTableView;
extern EfxTransformResourceTableView *gEfxCurrentTransformResourceTableSlot;
EfxTransformResourcePrefix *EfxTransformResource_Allocate(s32 resourceIndex, u8 pathKind, s32 sizeBytes);

typedef struct {
    EfxCurveVector offset;
    u8 pad34[8];
    u8 attachmentKind, attachmentSubselector;
    u8 refreshUnitAttachment : 1;
    u8 pad3F[0x45];
} CurveAttachmentDescriptor;
SYSTEM_DATA_ASSERT_SIZE(CurveAttachmentDescriptor, 0x84);

typedef struct {
    EfxTransformResourcePrefix base;
    CurveAttachmentDescriptor attachment;
} EfxAttachedPathResource;
SYSTEM_DATA_ASSERT_SIZE(EfxAttachedPathResource, 0x130);

typedef struct {
    EfxTransformResourcePrefix base;
    EfxCurve weight;
    CurveAttachmentDescriptor firstAttachment, secondAttachment;
} EfxLinearPathResourcePrefix;
SYSTEM_DATA_ASSERT_SIZE(EfxLinearPathResourcePrefix, 0x1c4);

typedef struct {
    EfxTransformResourcePrefix base;
    CurveAttachmentDescriptor firstAttachment, secondAttachment;
} EfxMultiPointPathResourcePrefix;
SYSTEM_DATA_ASSERT_SIZE(EfxMultiPointPathResourcePrefix, 0x1b4);

typedef struct {
    EfxCurve positionAlongPath, radius, angle;
    u8 pad30;
    u8 pad31Bit0 : 1;
    u8 useInitialAngle : 1;
    u8 pad32[0x4e];
} EfxPathControlPointResource;
SYSTEM_DATA_ASSERT_SIZE(EfxPathControlPointResource, 0x80);

typedef struct {
    EfxMultiPointPathResourcePrefix attachments;
    EfxPathControlPointResource controlPoint;
    EfxCurve pathParameter;
} EfxThreePointPathResourcePrefix;
SYSTEM_DATA_ASSERT_SIZE(EfxThreePointPathResourcePrefix, 0x244);

typedef struct {
    EfxMultiPointPathResourcePrefix attachments;
    EfxPathControlPointResource firstControlPoint, secondControlPoint;
    EfxCurve pathParameter;
} EfxFourPointPathResourcePrefix;
SYSTEM_DATA_ASSERT_SIZE(EfxFourPointPathResourcePrefix, 0x2c4);

typedef struct {
    EfxElementMatrix matrix;
    u16 key;
    u8 pad42[2];
    s32 unk44;
    u8 cacheValid : 1;
    u8 pad49[3];
} EfxAttachmentPositionCache;
SYSTEM_DATA_ASSERT_SIZE(EfxAttachmentPositionCache, 0x4c);

typedef struct EfxTransformAttachmentState {
    EfxElementMatrix scaledMatrix, unscaledMatrix;
    EfxElementVec4 position, rotation;
    u8 padA0[0x10];
    EfxElementVec4 scale, previousPosition, basisReference;
    EfxTransformResourcePrefix *resource;
    struct EfxTransformAttachmentState *prev, *next;
    s32 positionFx12, positionWhole;
    u16 key;
    s8 contextIndex;
    u8 attachmentTileX, attachmentTileY;
    u8 curvesUpdated : 1;
    u8 padFA[2];
    EfxAttachmentPositionCache firstAttachment;
} EfxTransformAttachmentState;
SYSTEM_DATA_ASSERT_SIZE(EfxTransformAttachmentState, 0x148);

typedef struct {
    EfxTransformAttachmentState base;
    EfxAttachmentPositionCache secondAttachment;
} EfxTwoAttachmentTransformState;
SYSTEM_DATA_ASSERT_SIZE(EfxTwoAttachmentTransformState, 0x194);

typedef struct {
    EfxTwoAttachmentTransformState attachments;
    s32 initialControlPointAngle;
} EfxThreePointPathTransformState;
SYSTEM_DATA_ASSERT_SIZE(EfxThreePointPathTransformState, 0x198);

typedef struct {
    EfxTwoAttachmentTransformState attachments;
    s32 initialFirstControlPointAngle, initialSecondControlPointAngle;
} EfxFourPointPathTransformState;
SYSTEM_DATA_ASSERT_SIZE(EfxFourPointPathTransformState, 0x19c);

typedef struct {
    EfxTransformAttachmentState *head, *tail;
} EfxTransformList;
SYSTEM_DATA_ASSERT_SIZE(EfxTransformList, 8);
extern EfxTransformList *gEfxCurrentTransformList;

s32 Curve_EvaluateAttachedMatrix(CurveAttachmentDescriptor *descriptor, EfxTransformAttachmentState *transform,
    EfxElementMatrix *attachmentMatrix, EfxElementMatrix *matrixOut);
void EfxTransform_SetSharedAttachmentOffset(u32 index, s8 x, s8 y);
void Curve_GetSharedAttachmentOffset(u32 index, s8 *x, s8 *y);

void EfxTransform_EvaluateFirstAttachmentMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);
void EfxTransform_EvaluateSecondAttachmentMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);

s32 EfxTransform_EvaluateAttachedPathFirstMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);
s32 EfxTransform_EvaluateAttachedPathSecondMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);
s32 EfxTransform_EvaluateLinearPathFirstMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);
s32 EfxTransform_EvaluateLinearPathSecondMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);
void EfxTransform_EvaluateThreePointPathFirstMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);
void EfxTransform_EvaluateThreePointPathSecondMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);
void EfxTransform_EvaluateFourPointPathFirstMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);
void EfxTransform_EvaluateFourPointPathSecondMatrix(EfxTransformAttachmentState *transform, EfxElementMatrix *matrixOut);

s32 Curve_EvaluateAttachedPosition(CurveAttachmentDescriptor *descriptor, EfxTransformAttachmentState *transform,
    EfxAttachmentPositionCache *cache, EfxElementVec4 *positionOut);
s32 Curve_EvaluateAttachedPositionCore(CurveAttachmentDescriptor *descriptor, EfxTransformAttachmentState *transform,
    EfxAttachmentPositionCache *cache, EfxElementVec4 *positionOut);

void Curve_InitAttachedPositionState(EfxAttachmentPositionCache *cache, u16 key);
BOOL EfxTransform_Create(s32 resourceIndex, s32 unused, u32 key, s32 contextIndex,
    u8 attachmentTileX, u8 attachmentTileY);
void EfxTransform_Init(EfxTransformAttachmentState *transform, u8 attachmentTileX, u8 attachmentTileY);
u32 EfxTransform_InitPath(EfxTransformAttachmentState *transform);
s32 EfxTransform_InitAttachedPath(EfxTransformAttachmentState *transform);
s32 EfxTransform_InitLinearPath(EfxTwoAttachmentTransformState *transform);
s32 EfxTransform_InitThreePointPath(EfxThreePointPathTransformState *transform);
s32 EfxTransform_InitFourPointPath(EfxFourPointPathTransformState *transform);

s32 EfxTransform_UpdateAttachedPath(EfxTransformAttachmentState *transform, s32 deltaFx12);
s32 EfxTransform_UpdateLinearPath(EfxTwoAttachmentTransformState *transform, s32 deltaFx12);
s32 EfxTransform_UpdateThreePointPath(EfxThreePointPathTransformState *transform, s32 deltaFx12);
s32 EfxTransform_UpdateFourPointPath(EfxFourPointPathTransformState *transform, u32 deltaFx12);
u32 EfxTransform_Update(EfxTransformAttachmentState *transform, s32 deltaFx12);
void EfxTransform_UpdateAll(s32 deltaFx12);
EfxTransformAttachmentState *EfxTransform_Find(u32 key, u32 resourceId);
void EfxTransform_ReleaseByKeyAndContext(u32 key, s32 contextIndex);
void EfxTransform_ReleaseExceptCurrentAndKey(s32 serial);
void EfxTransform_ReplaceResourceReferences(EfxTransformResourcePrefix *oldResource, EfxTransformResourcePrefix *newResource);
u32 EfxTransform_UpdateCurves(EfxTransformAttachmentState *transform, s32 positionDeltaFx12);
void EfxTransform_BuildMatrices(EfxTransformAttachmentState *transform, EfxElementVec4 *pathPosition);
void EfxTransform_EvaluatePathControlPoint(EfxPathControlPointResource *curves, s32 curvePosition,
    EfxElementVec4 *startPoint, EfxElementVec4 *endPoint, EfxElementVec4 *positionOut);
void EfxTransform_EvaluatePathControlPointWithAngle(EfxPathControlPointResource *curves, s32 curvePosition,
    EfxElementVec4 *startPoint, EfxElementVec4 *endPoint, EfxElementVec4 *positionOut, s32 angleOverride);
void EfxTransform_EvaluateFirstAttachmentPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);
void EfxTransform_EvaluateSecondAttachmentPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);

s32 EfxTransform_EvaluateAttachedPathFirstPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);
s32 EfxTransform_EvaluateAttachedPathSecondPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);
s32 EfxTransform_EvaluateLinearPathFirstPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);
s32 EfxTransform_EvaluateLinearPathSecondPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);
s32 EfxTransform_EvaluateThreePointPathFirstPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);
s32 EfxTransform_EvaluateThreePointPathSecondPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);
void EfxTransform_EvaluateFourPointPathFirstPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);
void EfxTransform_EvaluateFourPointPathSecondPosition(EfxTransformAttachmentState *transform, EfxElementVec4 *positionOut);

u8 *Curve_RelocateAttachedPosition(CurveAttachmentDescriptor *descriptor, s32 relocationDelta);
u8 *EfxTransformResource_RelocateVectorCurves(EfxTransformResourcePrefix *resource, s32 relocationDelta);
u8 *EfxTransformResource_RelocateControlPointCurves(EfxPathControlPointResource *controlPoint, s32 relocationDelta);
u8 *EfxTransformResource_RelocateAttachedPath(EfxAttachedPathResource *resource, s32 relocationDelta);
u8 *EfxTransformResource_RelocateLinearPath(EfxLinearPathResourcePrefix *resource, s32 relocationDelta);
u8 *EfxTransformResource_RelocateThreePointPath(EfxThreePointPathResourcePrefix *resource, s32 relocationDelta);
u8 *EfxTransformResource_RelocateFourPointPath(EfxFourPointPathResourcePrefix *resource, s32 relocationDelta);
void EfxTransformResource_Relocate(EfxTransformResourcePrefix *resource, s32 relocationDelta);

#endif
