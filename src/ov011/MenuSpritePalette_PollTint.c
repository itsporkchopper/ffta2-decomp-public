#include "types.h"

typedef struct {
    u8 pad0[0x58];
    void *p58;
} Ent;

typedef struct {
    u8 pad0[0x10];
    void *p10;
    u8 pad14[4];
    void *p18;
    u8 pad1c[0x148 - 0x1c];
    s8 b148;
} G;

extern G gMenuUnitListRuntimeHeader;
extern void func_02040580(void *, void *, void *, s32);
extern void Mem_Free(void *);
extern void func_020405dc(void *, void *, s32, s32);

s32 MenuSpritePalette_PollTint(Ent *self) {
    G *g = &gMenuUnitListRuntimeHeader;
    if (g->b148 < -1) return 0;
    if (self->p58 == 0) return 1;
    if (g->b148 < 0) {
        if (g->p18 != 0) {
            func_02040580(g->p10, self->p58, 0, 0);
            Mem_Free(g->p18);
            g->p18 = 0;
        }
        g->b148 = -1;
        return 1;
    }
    func_020405dc(g->p10, self->p58, 0x7fff, (u8)g->b148);
    g->b148 = g->b148 - 1;
    return 0;
}
