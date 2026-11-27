#include "types.h"
typedef struct { u8 pad[4]; s16 id; } C;
typedef struct {
    u8 pad0[0x1dc]; u16 f1dc, f1de; u32 f1e0; u8 pad1[8];
    u8 b0 : 2; u8 b2 : 1; u8 b3 : 1; u8 pad2 : 4;
    u8 pad3[0xb];
    s32 f1f8;
} G;
extern G *gEfxCurrentInstance;
extern void EfxSequence_ReleaseCommandsExceptEntry(void *, void *);

void EfxSequence_RequestReleaseOtherCommands(void *a, C *b, s32 c) {
    if (a == 0 || b == 0) return;
    if (c < 2) {
        EfxSequence_ReleaseCommandsExceptEntry(a, b);
        return;
    }
    gEfxCurrentInstance->b2 = 1;
    gEfxCurrentInstance->b3 = 0;
    gEfxCurrentInstance->f1f8 = b->id;
    gEfxCurrentInstance->f1dc = c;
    gEfxCurrentInstance->f1de = c;
    gEfxCurrentInstance->f1e0 = 0x1000;
}
