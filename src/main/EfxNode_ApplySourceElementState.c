#include "types.h"

typedef struct F { u8 pad[0x265]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; } F;
typedef struct O { u8 pad[0xec]; F *nodeResource; } O;
#define W(p, off) (*(s32 *)((u8 *)(p) + (off)))

extern void Color_MultiplyRgbaBytes(u8 *a, u8 *b, u8 *c);

void EfxNode_ApplySourceElementState(O *node, u8 *sourceElement)
{
    if (sourceElement == 0) return;
    if (node->nodeResource->b0) {
        W(node, 0x7c) += W(sourceElement, 0x90);
        W(node, 0x80) += W(sourceElement, 0x94);
        W(node, 0x84) += W(sourceElement, 0x98);
        W(node, 0x8c) += W(sourceElement, 0xa0);
        W(node, 0x90) += W(sourceElement, 0xa4);
        W(node, 0x94) += W(sourceElement, 0xa8);
        W(node, 0x9c) += W(sourceElement, 0xb0);
        W(node, 0xa0) += W(sourceElement, 0xb4);
        W(node, 0xa4) += W(sourceElement, 0xb8);
    }
    if (node->nodeResource->b1) {
        W(node, 0xe0) = (W(node, 0xe0) * W(sourceElement, 0x1d8)) >> 12;
        W(node, 0xe4) += W(sourceElement, 0x1dc);
        W(node, 0xe8) += W(sourceElement, 0x1e0);
    }
    if (node->nodeResource->b2) {
        W(node, 0xac) += W(sourceElement, 0xf0);
        W(node, 0xb0) += W(sourceElement, 0xf4);
        W(node, 0xb4) += W(sourceElement, 0xf8);
        W(node, 0xbc) += W(sourceElement, 0xd0);
        W(node, 0xc0) += W(sourceElement, 0xd4);
        W(node, 0xc4) += W(sourceElement, 0xd8);
    }
    if (node->nodeResource->b3) {
        W(node, 0xcc) = (W(node, 0xcc) * W(sourceElement, 0x100)) >> 12;
        W(node, 0xd0) = (W(node, 0xd0) * W(sourceElement, 0x104)) >> 12;
        W(node, 0xd4) = (W(node, 0xd4) * W(sourceElement, 0x108)) >> 12;
    }
    if (node->nodeResource->b4) Color_MultiplyRgbaBytes((u8 *)node + 0xdc, (u8 *)node + 0xdc, sourceElement + 0x1d0);
}
