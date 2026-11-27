#include "types.h"

typedef struct T { u8 **p; } T;
typedef struct P5 { u8 pad[0x252]; u16 elementCount; } P5;
typedef struct L {
    u8 pad0[0xd]; u8 b0d; u8 pad1[0x104 - 0xe]; s32 f104; u8 pad2[0x10a - 0x108]; u8 f10a; s8 contextIndex;
} L;
typedef struct K { u8 pad[0xd]; u8 b; } K;
extern T *gEfxCurrentNodeResourceTableSlot;
extern T *gEfxCurrentElementResourceTableSlot;
extern K *gEfxCurrentCommandContext;
extern L *EfxNode_Find(s32 a, s32 b, s32 c);
extern L *EfxNode_Create(void);
extern s32 EfxNode_Initialize(L *l, P5 *p, u8 *q, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void EfxNode_AddTransformKeyReference(s32 a, s32 b);
extern s32 Curve_EvaluateLinearIntegerChannel(P5 *p, s32 n);
extern void EfxNode_EmitElement(L *l, s32 t, s32 s);

u32 EfxNode_ActivateFromResources(s32 idx, s32 elementResourceId, s32 r2, s32 r3, s32 compoundKey, s32 s1, s32 sourceObject)
{
    L *node;
    P5 *nodeResource;
    u8 *elementResource;
    s32 i;
    s32 activationCount;
    nodeResource = (P5 *)gEfxCurrentNodeResourceTableSlot->p[idx];
    if (nodeResource == 0) return 0;
    if (nodeResource->elementCount == 0) return 0;
    if (elementResourceId == 0) return 0;
    elementResource = gEfxCurrentElementResourceTableSlot->p[elementResourceId];
    if (elementResource == 0) return 0;
    node = EfxNode_Find(compoundKey, s1, idx);
    if (node == 0) {
        node = EfxNode_Create();
        if (node == 0) return 0;
        if (EfxNode_Initialize(node, nodeResource, elementResource, r2, r3, compoundKey, s1, sourceObject) == 0) return 0;
        EfxNode_AddTransformKeyReference(compoundKey, node->contextIndex);
    }
    node->f104 = sourceObject;
    node->f10a = gEfxCurrentCommandContext->b;
    activationCount = Curve_EvaluateLinearIntegerChannel(nodeResource, r3 >> 12);
    i = 0;
    goto c;
b:
    EfxNode_EmitElement(node, r3, sourceObject);
    i++;
c:
    if (i < activationCount) goto b;
    return node->b0d;
}
