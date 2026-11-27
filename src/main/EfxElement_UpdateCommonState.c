#include "types.h"
typedef struct { s32 x, y, z, w; } V4;
typedef struct { u8 pad0[0x40]; u16 evaluationModulus; u8 pad1[2]; u8 b44; u8 pad2[2]; u8 b47; } P;
typedef struct { u8 pad[0x10]; P *compoundKey; } X;
typedef struct {
    u8 b0; u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; u8 pad0[0x10 - 2]; P *elementResource; u8 pad0b[0x1c - 0x14]; u32 initialContextCounter;
    s32 accumulator, wholeAccumulator, evaluationIndex, f2c, f30, f34, f38, f3c;
    V4 localPosition; u8 pad1[0x90 - 0x50]; V4 positionDelta, va0, vb0, vc0, vd0;
    u8 pad2[0x130 - 0xe0]; u8 b130[0x30]; V4 v160; V4 m170[4];
    u8 pad3[0x1d8 - 0x1b0 - 0x10 + 0x10]; s32 f1d8, f1dc, f1e0; u16 transformResourceId; u8 pad4[0x1ec - 0x1e6];
    u8 *sourceElement; void *sourceNodeKey; u16 sourceNodeResourceId; u16 h1f6;
} Q;
extern u32 *gEfxCurrentNodeContext;
extern void EfxNode_ProcessActivationSlots(s32 a, void *o);
extern void EfxElement_Release(void *o, void *x);
extern s32 FX_ModS32(s32 a, u32 b);
extern s32 Curve_EvaluateChannel(void *a, s32 b);
extern s32 FX_Div(s32 a, s32 b);
extern void Vec3_AddTo(V4 *a, V4 *b);
extern void Vec3_MultiplyFx32InPlace(V4 *a, s32 b);
extern void Vec3_DivideFx32InPlace(V4 *a, s32 b);
extern void EfxElement_UpdatePositionHistory(void *o);
extern u8 *EfxTransform_Find(void *h, u32 i);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern u8 *EfxNode_Find(void *a, s32 b, s32 c);
extern s32 EfxNode_ContainsElement(void *a, void *b);

s32 EfxElement_UpdateCommonState(Q *element, X *node, s32 dt)
{
    s32 m7, r4, r8, integrationCount, r10, fv, t;
    u8 *transform;
    V4 s;
    P *elementResource;
    if (element->initialContextCounter == *gEfxCurrentNodeContext) return 0;
    element->accumulator += dt;
    if (element->accumulator & 0x80000000) {
        element->accumulator = dt;
        element->evaluationIndex = 0;
    }
    if (element->f30 != 0 && element->accumulator > (element->f30 << 12)) {
        EfxNode_ProcessActivationSlots(3, element);
        EfxElement_Release(element, node);
        return 0;
    }
    integrationCount = (element->accumulator >> 12) - element->evaluationIndex;
    if (integrationCount <= 0) return 0;
    element->f2c++;
    element->wholeAccumulator = element->accumulator >> 12;
    elementResource = element->elementResource;
    if (elementResource->b47 != 0 && elementResource->evaluationModulus != 0) {
        element->evaluationIndex = FX_ModS32(element->wholeAccumulator, elementResource->evaluationModulus);
    } else {
        element->evaluationIndex = element->wholeAccumulator;
    }
    if (element->elementResource->b44 >= 0xa0) return integrationCount;
    m7 = element->f34 * Curve_EvaluateChannel(element->elementResource, element->evaluationIndex);
    r4 = m7 >> 12;
    r8 = element->f3c + Curve_EvaluateChannel((u8 *)element->elementResource + 0x20, element->evaluationIndex);
    fv = element->f38 + Curve_EvaluateChannel((u8 *)element->elementResource + 0x10, element->evaluationIndex);
    element->f1d8 = r4;
    element->f1e0 = r8;
    element->f1dc = fv;
    s.x = 0;
    r10 = (m7 >> 12) - r8;
    s.y = FX_Div(fv, -0xa000);
    r8 = 0;
    s.z = r8;
    goto cond;
body:
        if (r4 == 0) {
            Vec3_AddTo(&element->positionDelta, &element->va0);
        } else {
            Vec3_MultiplyFx32InPlace(&element->positionDelta, r10);
            Vec3_AddTo(&element->positionDelta, &element->va0);
            Vec3_DivideFx32InPlace(&element->positionDelta, r4);
            Vec3_AddTo(&element->positionDelta, &s);
        }
        Vec3_AddTo(&element->localPosition, &element->positionDelta);
        Vec3_AddTo(&element->va0, &element->vb0);
        Vec3_AddTo(&element->vc0, &element->vd0);
        r8++;
        element->vc0.x = (u16)element->vc0.x;
        element->vc0.y = (u16)element->vc0.y;
        element->vc0.z = (u16)element->vc0.z;
cond:
    if (r8 < integrationCount) goto body;
    if (element->f1) {
        transform = EfxTransform_Find(node->compoundKey, element->transformResourceId);
        if (transform != 0) {
            MI_CpuCopy8(transform, element->b130, 0x30);
            MI_CpuCopy8(transform + 0x40, element->m170, 0x40);
        }
    }
    if (element->f2) {
        u8 *r = EfxNode_Find(element->sourceNodeKey, element->h1f6, element->sourceNodeResourceId);
        if (r != 0) {
            if (EfxNode_ContainsElement(r, element->sourceElement) == 1) {
                element->v160 = *(V4 *)(element->sourceElement + 0x50);
                element->m170[3] = *(V4 *)(element->sourceElement + 0x50);
            }
        }
    }
    if (element->elementResource->b44 == 0) {
        EfxElement_UpdatePositionHistory(element);
        EfxNode_ProcessActivationSlots(2, element);
    }
    return integrationCount;
}
