#include "types.h"

typedef struct V4 { u32 a, b, c, d; } V4;
typedef struct R6 {
    u8 pad0[0x30]; u8 p30[0x10]; u8 p40[0x10]; u8 p50[0x10];
    u8 pad1[0xd8 - 0x60]; u8 pd8[0x34]; u8 p10c[0x34]; u8 p140[0x34]; u8 p174[0x34]; u8 p1a8[0x34]; u8 p1dc[0x88];
    u8 f264 : 2;
    u8 h264 : 2;
    u8 x264 : 2;
    u8 g264 : 2;
    u8 pad2[0x276 - 0x265]; u8 f276 : 1;
} R6;
typedef struct Nd { u8 pad[0x14]; struct Nd *previousElement; struct Nd *nextElement; } Nd;
typedef struct O {
    u8 pad0[0x18]; s32 cnt; u8 pad1[0x24 - 0x1c]; s32 wholeAccumulator; u8 pad2[0x8c - 0x28];
    V4 v8c, v9c, vac, vbc, vcc; s32 fdc, fe0, fe4, fe8; R6 *nodeResource; u8 pad3[0xf8 - 0xf0];
    Nd *activeHead; Nd *freeHead; Nd *activeTail; u8 pad4[0x11c - 0x104]; V4 v11c;
} O;
typedef struct S { u8 pad0[0x24]; s32 wholeAccumulator; u8 pad1[0x50 - 0x28]; V4 currentPosition; u8 previousPosition[0x10]; } S;

extern void Vec3_SubtractInPlace(V4 *a, u8 *b);
extern s32 Rand_NextBelowForEffects(s32 a);
extern s32 Curve_EvaluateChannel(u8 *a, s32 b);
extern void Curve_EvaluateVector(V4 *o, u8 *a, s32 b);
extern void Vec3_MultiplyIntegerInPlace(V4 *a, s32 b);
extern void Vec3_AddTo(V4 *a, V4 *b);
extern s32 Curve_EvaluateColorChannels(u8 *a, s32 b);
extern void EfxNode_EvaluateEmissionState(O *o, s32 a, S *s);
extern void EfxNode_ApplySourceElementState(O *o, S *s);
extern void EfxElement_InitializeByKind(Nd *n, O *o, s32 t);

void EfxNode_EmitElement(O *node, s32 emissionInput, S *sourceElement)
{
    Nd *element;
    s32 wholeEmissionInput;
    R6 *nodeResource = node->nodeResource;
    s32 rr;
    V4 a54, a44, a34, a24, a14, a04;
    volatile s32 a0;

    if (nodeResource == 0 || node->freeHead == 0) return;
    if (nodeResource->g264 == 3 || nodeResource->h264 == 2) {
        if (sourceElement != 0) {
            if (sourceElement->wholeAccumulator == 0) return;
            node->v11c = sourceElement->currentPosition;
            Vec3_SubtractInPlace(&node->v11c, sourceElement->previousPosition);
        } else {
            if (node->wholeAccumulator == 0) return;
        }
    }
    EfxNode_EvaluateEmissionState(node, emissionInput, sourceElement);
    node->cnt++;
    element = node->freeHead;
    {
        Nd *nextFreeElement = element->nextElement;
        if (nextFreeElement != 0) nextFreeElement->previousElement = 0;
        node->freeHead = nextFreeElement;
    }
    if (node->nodeResource->f264 == 2 && Rand_NextBelowForEffects(2) == 0) {
        if (node->activeTail != 0) node->activeTail->nextElement = element;
        element->previousElement = node->activeTail;
        element->nextElement = 0;
        node->activeTail = element;
        if (node->activeHead == 0) node->activeHead = element;
    } else {
        if (node->activeHead != 0) node->activeHead->previousElement = element;
        element->previousElement = 0;
        element->nextElement = node->activeHead;
        node->activeHead = element;
        if (node->activeTail == 0) node->activeTail = element;
    }
    wholeEmissionInput = emissionInput >> 12;
    node->fe0 = Curve_EvaluateChannel(nodeResource->p30, wholeEmissionInput);
    node->fe4 = Curve_EvaluateChannel(nodeResource->p40, wholeEmissionInput);
    node->fe8 = Curve_EvaluateChannel(nodeResource->p50, wholeEmissionInput);
    Curve_EvaluateVector(&a44, nodeResource->pd8, wholeEmissionInput);
    node->v8c = a44;
    Curve_EvaluateVector(&a34, nodeResource->p10c, wholeEmissionInput);
    node->v9c = a34;
    Curve_EvaluateVector(&a24, nodeResource->p140, wholeEmissionInput);
    node->vac = a24;
    if (nodeResource->f276) {
        Curve_EvaluateVector(&a54, nodeResource->p174, wholeEmissionInput);
        Vec3_MultiplyIntegerInPlace(&a54, node->cnt - 1);
        Vec3_AddTo(&node->vac, &a54);
        node->vbc.a = 0;
        node->vbc.b = 0;
        node->vbc.c = 0;
    } else {
        Curve_EvaluateVector(&a14, nodeResource->p174, wholeEmissionInput);
        node->vbc = a14;
    }
    Curve_EvaluateVector(&a04, nodeResource->p1a8, wholeEmissionInput);
    node->vcc = a04;
    rr = Curve_EvaluateColorChannels(nodeResource->p1dc, wholeEmissionInput);
    a0 = rr;
    node->fdc = rr;
    if (sourceElement != 0) EfxNode_ApplySourceElementState(node, sourceElement);
    EfxElement_InitializeByKind(element, node, emissionInput);
}
