#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u8 f0c;
    u8 f0d;
    u8 f0e;
    u8 f0f;
    u32 f10;
    u16 f14;
    u16 f16;
    u32 f18, f1c, f20, f24, f28;
    u8 pad2c[0xec - 0x2c];
    u32 fec;
    u32 pad_f0;
    u32 elementPool, activeElements, freeElements;
    u32 pad100;
    u32 f104;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 f109;
    u8 pad10a;
    u8 f10b;
    u8 pad10c[0x12c - 0x10c];
    u32 f12c, f130, f134;
} O;

extern void Mem_FreeAny(u32);

void EfxNode_ResetState(O *node, u8 v)
{
    if (node->elementPool != 0) Mem_FreeAny(node->elementPool);
    node->f0c = 0;
    node->f0d = v;
    node->f10 = 0;
    node->f0e = 0;
    node->f0f = 0;
    node->f14 = 0;
    node->f16 = 0;
    node->f18 = 0;
    node->f1c = 0;
    node->f20 = 0;
    node->f24 = 0;
    node->f28 = 0;
    node->fec = 0;
    node->elementPool = 0;
    node->activeElements = 0;
    node->freeElements = 0;
    node->f104 = 0;
    node->b0 = 1;
    node->b1 = 1;
    node->b2 = 0;
    node->f109 = 0;
    node->f10b = 0;
    node->f12c = 0;
    node->f130 = 0x1000;
    node->f134 = 0;
}
