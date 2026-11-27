#include "types.h"
#pragma opt_propagation off

typedef struct { s32 a, b; } P;
typedef struct { s32 x, y, z, w; } V16;
typedef struct { s32 x, y, z; } V12;

typedef struct EfxActiveElementLinkView { u8 pad[0x18]; struct EfxActiveElementLinkView *nextElement; } EfxActiveElementLinkView;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u8 pad14[0x1c - 0x14];
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    u8 pad2c[0x104 - 0x2c - 0xc0 + 0xc0 - 0xd8];
} Dummy;

typedef struct {
    u8 pad0[0x10];
    u8 pad10[0x10];
    u8 pad20[0x223 - 0x20];
    u8 attachmentTransformMode;
    u8 pad224[0x226 - 0x224];
    u16 transformResourceId;
} EfxNodeTransformResourceAccessView;

typedef struct {
    u8 pad0[0x10];
    u32 compoundKey;
    u8 pad14[0x1c - 0x14];
    s32 emissionLifetimeTicks;
    s32 accumulator;
    s32 wholeAccumulator;
    s32 emissionCheckAccumulator;
    u8 pad2c[0xec - 0x2c];
    EfxNodeTransformResourceAccessView *nodeResource;
    u32 pad_f0;
    u32 ff4;
    EfxActiveElementLinkView *activeHead;
    u8 padfc[0x104 - 0xfc];
    u8 *sourceElement;
    u8 pad108;
    u8 suppressNewEmission;
    u8 pad10a[0x10c - 0x10a];
    V16 f10c;
    P f11c;
    s32 f124;
    u8 pad128[0x12c - 0x128];
    s32 emissionBasisReferenceX, emissionBasisReferenceY, emissionBasisReferenceZ;
} EfxNodeUpdateAccessView;

extern void EfxElement_UpdateByKind(EfxActiveElementLinkView *, void *, s32);
extern V16 Curve_EvaluateVector(void *, s32);
extern u32 EfxNode_GetSourceTransformId(void *);
extern void *EfxTransform_Find(u32, u32);
extern void Mtx_SetCurrent(void *);
extern void Mtx_TransformPoint(void *, void *);
extern void Vec3_SubtractInPlace(void *, void *);
extern float _fflt(s32);
extern s32 Curve_EvaluateLinearIntegerChannel(void *, s32);
extern void EfxNode_EmitElement(void *, s32, s32);

typedef struct { u8 pad[0x264]; u8 a0 : 2; u8 a2 : 2; u8 a4 : 2; u8 a6 : 2; } EfxNodeResourceFlagAccessView;

u32 EfxNode_Update(EfxNodeUpdateAccessView *node, s32 increment)
{
    EfxActiveElementLinkView *element;
    EfxActiveElementLinkView *nextElement;
    V16 evaluatedVector;
    V16 vectorDifference;
    s32 nullSourceElementAddress, emissionLoopIndex, base;
    u32 transformResourceId;
    u8 attachmentTransformMode;
    u8 *sourceElement;

    if (node->nodeResource == 0) return 0;
    element = node->activeHead;
    if (element == 0) goto after;
    goto cond;
body:
    nextElement = element->nextElement;
    EfxElement_UpdateByKind(element, node, increment);
    element = nextElement;
cond:
    if (element != 0) goto body;
after:
    if (node->suppressNewEmission != 0) { u32 hasActiveElements; hasActiveElements = node->activeHead == 0 ? 0 : (hasActiveElements = 0, 1); return hasActiveElements; }
    if (node->emissionLifetimeTicks != 0 && node->accumulator >= (node->emissionLifetimeTicks << 12)) { u32 hasActiveElements; hasActiveElements = node->activeHead == 0 ? 0 : (hasActiveElements = 0, 1); return hasActiveElements; }
    node->accumulator += increment;
    if (node->accumulator & 0x80000000) {
        node->accumulator = increment;
        node->emissionCheckAccumulator = 0;
    }
    increment = node->accumulator >> 12;
    node->wholeAccumulator = increment;
    if (((EfxNodeResourceFlagAccessView *)node->nodeResource)->a6 == 3 || ((EfxNodeResourceFlagAccessView *)node->nodeResource)->a2 == 2) {
        evaluatedVector = Curve_EvaluateVector((u8 *)node->nodeResource + 0x70, node->wholeAccumulator);
        attachmentTransformMode = node->nodeResource->attachmentTransformMode;
        switch (attachmentTransformMode) {
        case 2:
        case 5:
            transformResourceId = node->nodeResource->transformResourceId;
        chk:
            if (transformResourceId != 0) {
                void *transform = EfxTransform_Find(node->compoundKey, transformResourceId);
                if (transform != 0) {
                    Mtx_SetCurrent(transform);
                    Mtx_TransformPoint(&evaluatedVector, &evaluatedVector);
                }
            }
            break;
        case 7:
            transformResourceId = EfxNode_GetSourceTransformId(node);
            goto chk;
        default:
            break;
        }
        if (node->wholeAccumulator != 0) {
            *(s64 *)&vectorDifference = *(s64 *)&evaluatedVector;
            Vec3_SubtractInPlace(&vectorDifference, &node->f10c);
            if (0.0f != _fflt(vectorDifference.x) || 0.0f != _fflt(vectorDifference.y) || 0.0f != _fflt(vectorDifference.z)) {
                *(s64 *)&node->f11c = *(s64 *)&vectorDifference;
                *(s64 *)&node->f10c = *(s64 *)&evaluatedVector;
            }
        } else {
            sourceElement = node->sourceElement;
            if (sourceElement != 0) {
                *(s64 *)&vectorDifference = *(s64 *)(sourceElement + 0x50);
                Vec3_SubtractInPlace(&vectorDifference, node->sourceElement + 0x60);
                *(s64 *)&node->f11c = *(s64 *)&vectorDifference;
            } else {
                node->f11c.a = 0;
                node->f11c.b = 0;
            }
            node->f10c = evaluatedVector;
            node->emissionBasisReferenceX = 0;
            node->emissionBasisReferenceY = 0x1000;
            node->emissionBasisReferenceZ = 0;
        }
    }
    if (node->sourceElement != 0) { u32 hasActiveElements; hasActiveElements = node->activeHead == 0 ? 0 : (hasActiveElements = 0, 1); return hasActiveElements; }
    base = node->accumulator;
    if (Curve_EvaluateLinearIntegerChannel((u8 *)node->nodeResource + 0x10, increment) > (base - node->emissionCheckAccumulator) >> 12) return 1;
    node->emissionCheckAccumulator = base;
    base = Curve_EvaluateLinearIntegerChannel(node->nodeResource, increment);
    emissionLoopIndex = 0;
    nullSourceElementAddress = 0;
    goto c2;
b2:
    EfxNode_EmitElement(node, node->accumulator, nullSourceElementAddress);
    emissionLoopIndex++;
c2:
    if (emissionLoopIndex < base) goto b2;
    return 1;
}
