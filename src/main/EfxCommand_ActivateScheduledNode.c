#include "types.h"

typedef struct {
    u8 f0;
    u8 pad1;
    u8 f2;
    u8 pad3;
    u8 pad4[4];
    s32 f8;
    s32 fc;
    u16 f10;
    u16 f12;
    u8 f14 : 1;
} A;
typedef struct { u8 pad[4]; s16 f4; u8 pad2[2]; s32 f8; } B;
extern struct { u32 **p; } *gEfxCurrentNodeResourceTableSlot;
extern void EfxCommand_EnsureNodeTransformTree(void *, u32, s32);
extern void EfxNode_ActivateFromResources(u32, u32, s32, s32, s32, s32, s32);

void EfxCommand_ActivateScheduledNode(A *a, B *b)
{
    s32 r;
    if (a->f10 == 0) return;
    if (a->f8 > (b->f8 >> 12)) return;
    if (a->f14 == 0) {
        r = b->f4;
    } else {
        r = b->f4 | (a->f0 << 8);
        EfxCommand_EnsureNodeTransformTree(b, (*(u32 **)gEfxCurrentNodeResourceTableSlot)[a->f10], a->f0);
    }
    if (a->f2 == 0) {
        EfxNode_ActivateFromResources(a->f10, a->f12, a->fc - a->f8, b->f8 - (a->f8 << 12), r, a->f0, 0);
    } else {
        EfxNode_ActivateFromResources(a->f10, a->f12, 0, b->f8 - (a->f8 << 12), r, a->f0, 0);
    }
}
