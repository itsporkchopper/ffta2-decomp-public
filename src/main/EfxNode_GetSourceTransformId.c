#include "types.h"

typedef struct B { u8 pad[0x223]; u8 k; } B;
typedef struct A { u8 pad[0xc]; B *nodeResource; } A;

u32 EfxNode_GetSourceTransformId(u8 *node)
{
    A *sourceObject = *(A **)(node + 0x104);
    B *nodeResource;
    if (sourceObject == 0) return 0;
    nodeResource = sourceObject->nodeResource;
    if (nodeResource == 0) return 0;
    switch (nodeResource->k) {
    case 0:
    case 1:
        return 0;
    case 7:
        return *(u16 *)((u8 *)sourceObject + 0x1e4);
    default:
        return *(u16 *)((u8 *)nodeResource + 0x226);
    }
}
