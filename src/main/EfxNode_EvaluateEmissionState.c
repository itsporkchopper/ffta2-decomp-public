#include "types.h"

typedef struct E { u8 pad[0x222]; u8 k; u8 k2; u8 pad2[0x226 - 0x224]; u16 h; } E;
typedef struct S { u8 pad0[0xc]; E *nodeResource; u8 pad1[0x40 - 0x10]; s32 localPositionX, localPositionY, localPositionZ; u8 pad2[0x50 - 0x4c]; s32 currentPositionX, currentPositionY, currentPositionZ; } S;
typedef struct O { u8 pad[0x6c]; s32 emissionPositionX, emissionPositionY, emissionPositionZ, pad78, positionDeltaX, positionDeltaY, positionDeltaZ; u8 pad2[0xec - 0x88]; E *nodeResource; } O;

extern void func_0202c22c(O *o, s32 t);
extern void func_0202c3f4(O *o, s32 t);
extern void func_0202c714(O *o, s32 t);
extern void func_0202ca30(O *o, s32 t);
extern void func_0202ced4(O *o, s32 t);
extern void func_0202d250(O *o, s32 t);
extern void func_0202d574(O *o, s32 t);
extern void func_0202d890(O *o, s32 t);

void EfxNode_EvaluateEmissionState(O *node, s32 evaluationInput, S *sourceElement)
{
    if (node->nodeResource == 0) return;
    switch (node->nodeResource->k) {
    case 0:
        node->emissionPositionX = 0;
        node->emissionPositionY = 0;
        node->emissionPositionZ = 0;
        node->positionDeltaX = 0;
        node->positionDeltaY = 0;
        node->positionDeltaZ = 0;
        break;
    case 1: func_0202c22c(node, evaluationInput); break;
    case 2: func_0202c3f4(node, evaluationInput); break;
    case 3: func_0202c714(node, evaluationInput); break;
    case 4: func_0202ca30(node, evaluationInput); break;
    case 5: func_0202ced4(node, evaluationInput); break;
    case 6: func_0202d250(node, evaluationInput); break;
    case 7: func_0202d574(node, evaluationInput); break;
    case 8: func_0202d890(node, evaluationInput); break;
    }
    if (sourceElement == 0) return;
    switch (node->nodeResource->k2) {
    case 0:
    L0:
        node->emissionPositionX += sourceElement->currentPositionX;
        node->emissionPositionY += sourceElement->currentPositionY;
        node->emissionPositionZ += sourceElement->currentPositionZ;
        return;
    case 2:
        if (node->nodeResource->h != sourceElement->nodeResource->h) goto L0;
        node->emissionPositionX += sourceElement->localPositionX;
        node->emissionPositionY += sourceElement->localPositionY;
        node->emissionPositionZ += sourceElement->localPositionZ;
        return;
    case 7:
        node->emissionPositionX += sourceElement->localPositionX;
        node->emissionPositionY += sourceElement->localPositionY;
        node->emissionPositionZ += sourceElement->localPositionZ;
        return;
    }
}
