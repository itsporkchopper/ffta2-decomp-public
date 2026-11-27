#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
typedef struct { u8 pad0[0x20]; u8 sub[0x203]; u8 b223; u8 pad1[2]; u16 h226; } A;
typedef struct { u8 pad0[0x44]; u8 b44; u8 pad1[4]; u8 b49 : 1; u8 b49_1 : 1; u8 pad2[1]; u8 b4b_0 : 1; u8 b4b_1 : 1; u8 b4b_2 : 1; u8 b4b_3 : 1; } P;
typedef struct { u8 pad0[0xe]; u8 be; u8 resourceId; u32 compoundKey; } Q0;
typedef struct { u8 pad0[4]; Q0 *node; u8 pad1[0x50 - 8]; V4 currentPosition; } Q;
typedef struct S {
    u8 pad0[0x10]; u8 *compoundKey; u8 pad1[0x6c - 0x14]; V4 emissionPosition; V4 positionDelta, v8c, v9c, vac, vbc, vcc;
    u32 fdc, fe0, fe4, fe8; A *nodeResource; u32 elementResource; u8 pad2[0x104 - 0xf4]; Q *sourceElement;
} S;
typedef struct { u8 pad[0xc]; A *f0c; } R;
typedef struct O {
    u8 b0; u8 fl1; u16 h2; S *node; u8 *transformMatrix; A *nodeResource; P *elementResource; u8 pad0[0x1c - 0x14]; u32 initialContextCounter;
    u32 f20, f24, f28, f2c, f30, f34, f38, f3c;
    V4 localPosition, currentPosition, previousPosition; u8 pad1[0x90 - 0x70]; V4 positionDelta, va0, vb0, vc0, vd0, ve0, vf0, v100;
    u8 pad2[0x120 - 0x110]; u32 f120, f124, f128; u8 pad3[0x130 - 0x12c];
    u8 b130[0x30]; V4 v160, v170, v180, v190, v1a0;
    s32 activationMarks[8]; u32 f1d0; u32 f1d4; u32 f1d8, f1dc, f1e0; u16 transformResourceId; u16 pad_e6; u32 f1e8;
    S *sourceElement; u8 *sourceNodeKey; u16 sourceNodeResourceId, h1f6;
} O;
extern void EfxTransform_Create(u16 h, s32 z, O *o, s32 x, s32 a, s32 b);
extern u8 *EfxTransform_Find(void *h, u32 id);
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(V4 *a, V4 *b);
extern void MI_CpuCopy8(void *a, void *b, u32 n);
extern s32 EfxNode_GetSourceTransformId(S *s);
extern void MTX_Identity44_(void *a);
extern s32 Curve_EvaluateLinearIntegerChannel(void *a, s32 t);
extern void Color_ModulateRgbaArray(void *a, void *b, void *c, s32 d);
extern void EfxNode_ProcessActivationSlots(s32 a, void *o);
extern struct { u8 pad[0xc]; s8 b0c; } *gEfxCurrentCommandContext;
extern struct { u8 pad[0x34]; u32 f34; } data_0212876c;
extern u8 data_021287a0[];
extern u32 *gEfxCurrentNodeContext;
extern struct { u8 pad[0x10]; u32 f10; } *gEfxCurrentNode;

s32 EfxElement_InitializeCommonState(O *element, S *node, s32 t)
{
    A *nodeResource;
    u8 *transform;
    S *sourceObject;
    u32 zero;
    s32 i;
    u32 v;
    nodeResource = node->nodeResource;
    element->nodeResource = nodeResource;
    if (nodeResource == 0) return 0;
    element->elementResource = (P *)node->elementResource;
    if (element->elementResource == 0) return 0;
    element->node = node;
    zero = 0;
    element->transformMatrix = (u8 *)zero;
    element->fl1 &= ~2;
    element->fl1 &= ~4;
    element->localPosition = node->emissionPosition;
    element->positionDelta = node->positionDelta;
    switch (nodeResource->b223) {
    case 2:
        if (element->elementResource->b4b_3) {
            EfxTransform_Create(element->nodeResource->h226, 0, element, gEfxCurrentCommandContext->b0c, 0, 0);
            element->transformMatrix = EfxTransform_Find((void *)(u16)(u32)element, element->nodeResource->h226);
        } else {
            element->transformMatrix = EfxTransform_Find(node->compoundKey, element->nodeResource->h226);
        }
        if (element->transformMatrix != 0) {
            Mtx_SetCurrent(element->transformMatrix);
            Mtx_TransformPoint(&element->localPosition, &element->currentPosition);
        }
        break;
    case 6:
        transform = EfxTransform_Find(node->compoundKey, element->nodeResource->h226);
        element->transformMatrix = transform;
        if (transform != 0) {
            MI_CpuCopy8(transform, element->b130, 0x80);
            element->transformMatrix = element->b130;
            Mtx_SetCurrent(element->transformMatrix);
            Mtx_TransformPoint(&element->localPosition, &element->currentPosition);
        }
        break;
    case 7:
        element->transformResourceId = EfxNode_GetSourceTransformId(node);
        if (element->transformResourceId != 0) {
            transform = EfxTransform_Find(node->compoundKey, element->transformResourceId);
            element->transformMatrix = transform;
            if (transform != 0) {
                Mtx_SetCurrent(transform);
                Mtx_TransformPoint(&element->localPosition, &element->currentPosition);
                if (((R *)node->sourceElement)->f0c->b223 == 9) {
                    MI_CpuCopy8(element->transformMatrix, element->b130, 0x80);
                    element->transformMatrix = element->b130;
                    element->fl1 |= 2;
                }
            }
        }
        break;
    case 9:
        element->transformResourceId = element->nodeResource->h226;
        transform = EfxTransform_Find(node->compoundKey, element->transformResourceId);
        element->transformMatrix = transform;
        if (transform != 0) {
            MI_CpuCopy8(transform, element->b130, 0x80);
            element->transformMatrix = element->b130;
            element->fl1 |= 2;
        }
        break;
    case 10:
        sourceObject = (S *)node->sourceElement;
        if (sourceObject == 0) {
            element->transformMatrix = 0;
        } else {
            Q *sourceElement = (Q *)sourceObject;
            element->sourceElement = sourceObject;
            element->sourceNodeKey = (u8 *)sourceElement->node->compoundKey;
            element->sourceNodeResourceId = sourceElement->node->resourceId;
            element->h1f6 = sourceElement->node->be;
            element->transformMatrix = element->b130;
            MTX_Identity44_(element->b130);
            element->v160 = sourceElement->currentPosition;
            MTX_Identity44_(&element->v170);
            element->v1a0 = sourceElement->currentPosition;
            element->fl1 |= 4;
        }
        break;
    default:
        element->transformMatrix = 0;
        element->currentPosition = element->localPosition;
        break;
    }
    element->previousPosition = element->currentPosition;
    element->f30 = Curve_EvaluateLinearIntegerChannel(nodeResource->sub, t);
    element->f34 = node->fe0;
    element->f38 = node->fe4;
    element->f3c = node->fe8;
    element->va0 = node->v8c;
    element->vb0 = node->v9c;
    element->vc0 = node->vac;
    element->vd0 = node->vbc;
    element->ve0 = node->vcc;
    if (element->elementResource->b49_1) element->f1d0 = node->fdc; else element->f1d0 = 0x10101010;
    if (data_0212876c.f34 != 0x10101010) {
        Color_ModulateRgbaArray(&element->f1d0, data_021287a0, &element->f1d0, 1);
    }
    element->vf0 = element->vc0;
    element->v100 = element->ve0;
    element->f28 = 0;
    element->f20 = 0;
    element->f24 = 0;
    element->b0 = element->elementResource->b44;
    i = 0;
    goto cond;
body:
    element->activationMarks[i] = -1;
    i++;
cond:
    if (i < 8) goto body;
    element->f2c = 0;
    element->h2 = 0;
    element->fl1 &= ~1;
    element->f120 = 0;
    element->f124 = 0x1000;
    element->f128 = 0;
    element->initialContextCounter = *gEfxCurrentNodeContext;
    element->f1d8 = element->f34;
    element->f1e0 = element->f3c;
    element->f1dc = element->f38;
    if (element->elementResource->b44 == 0) EfxNode_ProcessActivationSlots(1, element);
    element->f1e8 = gEfxCurrentNode->f10;
    return 1;
}
